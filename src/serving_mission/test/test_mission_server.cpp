// The server runs on a single-threaded executor on purpose: a callback that blocks makes these
// tests fail.

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "serving_mission/mission_server.hpp"

using namespace std::chrono_literals;
using serving_interfaces::msg::Outcome;
using serving_mission::Mission;
using serving_mission::MissionServer;
using serving_mission::MissionState;
using ServeOrder = MissionServer::ServeOrder;
using ClientGoalHandle = rclcpp_action::ClientGoalHandle<ServeOrder>;

namespace
{

// How fast the server must answer, even while an order is running.
constexpr auto kResponseTime = 1s;

// Lets a test control the mission and see what the server did with it.
struct MissionProbe
{
  std::atomic<int> ticks_until_end{3};
  std::atomic<bool> fails{false};
  std::atomic<int> ticks{0};
  std::atomic<int> halts{0};
};

class ProbedMission : public Mission
{
public:
  explicit ProbedMission(std::shared_ptr<MissionProbe> probe)
  : probe_(std::move(probe))
  {
  }

  MissionState tick() override
  {
    ++probe_->ticks;
    if (++own_ticks_ < probe_->ticks_until_end)
    {
      return MissionState::Running;
    }
    return probe_->fails ? MissionState::Failed : MissionState::Succeeded;
  }

  void halt() override
  {
    ++probe_->halts;
  }

  std::string status() const override
  {
    return "testing";
  }

private:
  std::shared_ptr<MissionProbe> probe_;
  int own_ticks_{0};
};

}  // namespace

class MissionServerTest : public ::testing::Test
{
protected:
  static void SetUpTestSuite()
  {
    rclcpp::init(0, nullptr);
  }

  static void TearDownTestSuite()
  {
    rclcpp::shutdown();
  }

  void SetUp() override
  {
    rclcpp::NodeOptions options;
    options.parameter_overrides(
      {{"items", std::vector<std::string>{"food", "beverage"}},
       {"locations", std::vector<std::string>{"table_1", "table_2"}},
       {"tick_period_ms", 10}});
    server_ = std::make_shared<MissionServer>(
      [probe = probe_](const serving_mission::Order &)
      { return std::make_unique<ProbedMission>(probe); }, options);
    client_node_ = std::make_shared<rclcpp::Node>("test_client");
    client_ = rclcpp_action::create_client<ServeOrder>(client_node_, "serve_order");

    server_executor_.add_node(server_);
    client_executor_.add_node(client_node_);
    server_thread_ = std::thread([this]() { server_executor_.spin(); });
    client_thread_ = std::thread([this]() { client_executor_.spin(); });
    ASSERT_TRUE(client_->wait_for_action_server(5s));
  }

  void TearDown() override
  {
    stopServer();
    client_executor_.cancel();
    client_thread_.join();
  }

  void stopServer()
  {
    if (server_thread_.joinable())
    {
      server_executor_.cancel();
      server_thread_.join();
      server_executor_.remove_node(server_);
      server_.reset();
    }
  }

  // Makes the mission last about three seconds, much longer than kResponseTime.
  void useLongMission()
  {
    probe_->ticks_until_end = 300;
  }

  // Returns nullptr if the order was rejected or the server did not answer in time.
  ClientGoalHandle::SharedPtr sendOrder(const std::string & item, const std::string & location)
  {
    ServeOrder::Goal goal;
    goal.order_name = item;
    goal.delivery_location = location;
    rclcpp_action::Client<ServeOrder>::SendGoalOptions options;
    options.feedback_callback =
      [this](ClientGoalHandle::SharedPtr, std::shared_ptr<const ServeOrder::Feedback> feedback)
    {
      if (feedback->status == "testing")
      {
        ++feedback_count_;
      }
    };
    auto response = client_->async_send_goal(goal, options);
    answered_ = response.wait_for(kResponseTime) == std::future_status::ready;
    return answered_ ? response.get() : nullptr;
  }

  // Waits until the mission has been ticked, so the order is really running.
  bool waitUntilRunning()
  {
    return waitFor([this]() { return probe_->ticks > 0; });
  }

  static bool waitFor(const std::function<bool()> & condition)
  {
    const auto deadline = std::chrono::steady_clock::now() + 2s;
    while (!condition())
    {
      if (std::chrono::steady_clock::now() > deadline)
      {
        return false;
      }
      std::this_thread::sleep_for(5ms);
    }
    return true;
  }

  std::shared_ptr<MissionProbe> probe_ = std::make_shared<MissionProbe>();
  std::atomic<int> feedback_count_{0};
  bool answered_{false};

  std::shared_ptr<MissionServer> server_;
  rclcpp::Node::SharedPtr client_node_;
  rclcpp_action::Client<ServeOrder>::SharedPtr client_;
  rclcpp::executors::SingleThreadedExecutor server_executor_;
  rclcpp::executors::SingleThreadedExecutor client_executor_;
  std::thread server_thread_;
  std::thread client_thread_;
};

using Step1AcceptOrReject = MissionServerTest;
using Step2RunOrder = MissionServerTest;
using Step3Cancel = MissionServerTest;

// Step 1: accept or reject

TEST_F(Step1AcceptOrReject, AcceptsKnownOrder)
{
  EXPECT_NE(sendOrder("food", "table_1"), nullptr);
}

TEST_F(Step1AcceptOrReject, RejectsUnknownItem)
{
  EXPECT_EQ(sendOrder("pizza", "table_1"), nullptr);
  EXPECT_TRUE(answered_) << "The server did not answer in time";
}

TEST_F(Step1AcceptOrReject, RejectsUnknownLocation)
{
  EXPECT_EQ(sendOrder("food", "table_9"), nullptr);
  EXPECT_TRUE(answered_) << "The server did not answer in time";
}

// Step 2: run without blocking

TEST_F(Step2RunOrder, SucceedsWhenMissionSucceeds)
{
  const auto goal = sendOrder("food", "table_1");
  ASSERT_NE(goal, nullptr);
  auto result = client_->async_get_result(goal);
  ASSERT_EQ(result.wait_for(3s), std::future_status::ready) << "The order never finished";
  EXPECT_EQ(result.get().code, rclcpp_action::ResultCode::SUCCEEDED);
  EXPECT_EQ(result.get().result->outcome.code, Outcome::SUCCESS);
}

TEST_F(Step2RunOrder, AbortsWhenMissionFails)
{
  probe_->fails = true;
  const auto goal = sendOrder("food", "table_1");
  ASSERT_NE(goal, nullptr);
  auto result = client_->async_get_result(goal);
  ASSERT_EQ(result.wait_for(3s), std::future_status::ready) << "The order never finished";
  EXPECT_EQ(result.get().code, rclcpp_action::ResultCode::ABORTED);
  EXPECT_NE(result.get().result->outcome.code, Outcome::SUCCESS)
    << "A failed order must not report SUCCESS, which is the default value of the code";
}

TEST_F(Step2RunOrder, PublishesStatusAsFeedback)
{
  useLongMission();
  // Keep the handle: the client drops feedback for goals that nobody holds.
  const auto goal = sendOrder("food", "table_1");
  ASSERT_NE(goal, nullptr);
  EXPECT_TRUE(waitFor([this]() { return feedback_count_ > 0; }));
}

TEST_F(Step2RunOrder, RejectsSecondOrderWhileBusy)
{
  useLongMission();
  ASSERT_NE(sendOrder("food", "table_1"), nullptr);
  ASSERT_TRUE(waitUntilRunning());
  EXPECT_EQ(sendOrder("beverage", "table_2"), nullptr);
  EXPECT_TRUE(answered_) << "The server did not answer in time. Is a callback blocking?";
}

TEST_F(Step2RunOrder, AcceptsNewOrderAfterFinishing)
{
  const auto goal = sendOrder("food", "table_1");
  ASSERT_NE(goal, nullptr);
  auto result = client_->async_get_result(goal);
  ASSERT_EQ(result.wait_for(3s), std::future_status::ready) << "The order never finished";
  // The result can arrive just before the server is ready again, so allow a retry.
  EXPECT_TRUE(waitFor([this]() { return sendOrder("beverage", "table_2") != nullptr; }));
}

// Step 3: cancel and shut down

TEST_F(Step3Cancel, CancelStopsTheMission)
{
  useLongMission();
  const auto goal = sendOrder("food", "table_1");
  ASSERT_NE(goal, nullptr);
  ASSERT_TRUE(waitUntilRunning());
  auto result = client_->async_get_result(goal);

  auto cancel = client_->async_cancel_goal(goal);
  ASSERT_EQ(cancel.wait_for(kResponseTime), std::future_status::ready)
    << "The cancel was not answered. Is a callback blocking?";
  ASSERT_EQ(cancel.get()->goals_canceling.size(), 1u) << "The cancel was refused";

  ASSERT_EQ(result.wait_for(kResponseTime), std::future_status::ready)
    << "The cancel was accepted, but the order kept running";
  EXPECT_EQ(result.get().code, rclcpp_action::ResultCode::CANCELED);
  EXPECT_EQ(result.get().result->outcome.code, Outcome::CANCELED);
  EXPECT_EQ(probe_->halts, 1) << "The mission must be halted, or the robot keeps moving";

  const int ticks = probe_->ticks;
  std::this_thread::sleep_for(100ms);
  EXPECT_EQ(probe_->ticks, ticks) << "The mission is still being ticked";
}

TEST_F(Step3Cancel, AcceptsNewOrderAfterCancel)
{
  useLongMission();
  const auto goal = sendOrder("food", "table_1");
  ASSERT_NE(goal, nullptr);
  ASSERT_TRUE(waitUntilRunning());
  client_->async_cancel_goal(goal);
  EXPECT_TRUE(waitFor([this]() { return sendOrder("beverage", "table_2") != nullptr; }));
}

TEST_F(Step3Cancel, ShutdownStopsTheMission)
{
  useLongMission();
  ASSERT_NE(sendOrder("food", "table_1"), nullptr);
  ASSERT_TRUE(waitUntilRunning());

  const auto start = std::chrono::steady_clock::now();
  stopServer();
  EXPECT_LT(std::chrono::steady_clock::now() - start, kResponseTime)
    << "Shutdown waited for the whole order";
  EXPECT_EQ(probe_->halts, 1) << "The mission must be halted, or the robot keeps moving";
}
