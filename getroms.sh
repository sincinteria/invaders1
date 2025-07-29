#!/bin/bash
cd "$(dirname "$0")"
for ROM in e f g h ; do
    wget -q -O "rom/invaders.${ROM}" "https://github.com/JimKnowler/SpaceInvaders8080/raw/refs/heads/master/roms/spaceinvaders/invaders.${ROM}"
done
