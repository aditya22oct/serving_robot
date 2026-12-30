#!/usr/bin/env bash
# Open the development container. See the README for the available commands.
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

HOST_UID="$(id -u)"
HOST_GID="$(id -g)"
COMPOSE_FILE=compose.yaml
export HOST_UID HOST_GID COMPOSE_FILE

# WSL can expose /dev/dri without a usable Linux GPU behind it, so skip it there.
if [[ -e /dev/dri/renderD128 ]] && ! grep -qi microsoft /proc/version; then
  RENDER_GID="$(stat -c %g /dev/dri/renderD128)"
  VIDEO_GID="$(getent group video | cut -d: -f3 || true)"
  VIDEO_GID="${VIDEO_GID:-$HOST_GID}"
  COMPOSE_FILE=compose.yaml:compose.gpu.yaml
  export RENDER_GID VIDEO_GID
fi

case "${1:-}" in
  pull)
    docker compose pull
    ;;
  build)
    docker compose build
    ;;
  stop)
    docker compose down
    ;;
  root)
    docker compose up -d
    docker compose exec -u root dev bash
    ;;
  *)
    docker compose up -d
    if [[ $# -eq 0 ]]; then
      set -- bash
    fi
    docker compose exec dev /ros_entrypoint.sh "$@"
    ;;
esac
