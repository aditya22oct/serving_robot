# How a skill or an order ended. Every serving action returns one.

uint16 SUCCESS=0
uint16 CANCELED=1
uint16 TIMEOUT=2
uint16 NOT_FOUND=3       # The object or target was not detected
uint16 UNREACHABLE=4     # The robot cannot get there
uint16 GRASP_FAILED=5
uint16 INTERNAL_ERROR=99

uint16 code
string message           # For people. Programs must use the code
