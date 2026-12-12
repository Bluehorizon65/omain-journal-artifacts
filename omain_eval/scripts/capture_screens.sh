#!/usr/bin/env bash
# usage: capture_screens.sh  (run while the app is busy); takes 3 shots 10 s apart
mkdir -p omain_eval/figures/raw
for i in 1 2 3; do
  (command -v gnome-screenshot >/dev/null && gnome-screenshot -f omain_eval/figures/raw/shot$i.png) || \
  (command -v scrot >/dev/null && scrot omain_eval/figures/raw/shot$i.png) || import -window root omain_eval/figures/raw/shot$i.png
  sleep 10
done
