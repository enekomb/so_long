#!/bin/bash
# A screen, a door to it from the browser, and the game. Closing the game starts it again.
set -euo pipefail

SCREEN=:1
SCREEN_PORT=5901
WEB_PORT=8080
MAP=${MAP:-maps/small.ber}
SQUARE_SIZE=32

# The screen measures the same as the game: the squares of the map and one more row, for the movements.
measure_screen() {
    local first_row rows
    read -r first_row < "$MAP"
    rows=$(grep -c . "$MAP")
    echo "$((${#first_row} * SQUARE_SIZE))x$(((rows + 1) * SQUARE_SIZE))"
}

wait_for_screen() {
    until (: < "/dev/tcp/localhost/$SCREEN_PORT") 2> /dev/null; do sleep 0.2; done
}

Xtigervnc "$SCREEN" -geometry "$(measure_screen)" -depth 24 -SecurityTypes None -localhost &
wait_for_screen
websockify --web /usr/share/novnc "$WEB_PORT" "localhost:$SCREEN_PORT" &

export DISPLAY=$SCREEN
while true; do
    ./so_long "$MAP" || sleep 2
done
