#!/bin/bash

# Exit immediately if a command fails
set -e

# Build the project
cmake --build build

# Change to bin directory
cd bin

# Run the executable
./main
