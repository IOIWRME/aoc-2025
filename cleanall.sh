#!/bin/sh

for i in 1 2 3 4 5 6 7 8 9 A B C; do cd "$i"; pwd; make clean; echo; cd ../; done
