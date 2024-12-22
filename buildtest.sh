#!/bin/bash

# Set the optional --getst-filter parameter if provided
GETST_FILTER=""
if [ ! -z "$1" ]; then
    GETST_FILTER="--gtest_filter=$1"
fi

cd ninja && cmake -G Ninja .. -DENABLE_TESTS=ON && ninja && cd .. && echo "" && ./ninja/code-grader-tests $GETST_FILTER
