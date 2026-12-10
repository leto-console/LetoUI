#!/usr/bin/env bash

echo "[LetoUI] Собираем проект..."
set -e

(
    cd "$(dirname "$0")" || exit 1

    case "$(uname -s)" in
        Darwin) ./preset_setup.sh LetoUI macos-debug;;
        *)      ./preset_setup.sh LetoUI linux-debug ;;
    esac

    ./preset_setup.sh LetoUI stm32f411xe-debug
)
