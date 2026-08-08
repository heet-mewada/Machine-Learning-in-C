#!/bin/sh

set -xe

clang -Wall -Werror -Wextra -o main main.c
./main
