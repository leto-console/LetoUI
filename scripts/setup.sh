#!/bin/bash

echo "[LetoUI] Собираем проект..."
set -e

(
    cd "$(dirname "${BASH_SOURCE}")" || exit 1

    case "$(uname -s)" in
        Darwin) ./preset_setup.sh LetoUI macos-debug;;
        *)      ./preset_setup.sh LetoUI linux-debug ;;
    esac

    ./preset_setup.sh LetoUI stm32f411xe-debug
)
