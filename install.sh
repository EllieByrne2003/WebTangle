#!/bin/bash

# Call makefile first
make out/libwt.a

# Variables
LIB_NAME="wt"
INCLUDE_DIR="/usr/include/${LIB_NAME}"
LIB_DIR="/usr/local/lib"

# Clear folder
sudo rm -r $INCLUDE_DIR

# Create directories
sudo mkdir -p $INCLUDE_DIR

# Copy header files to include directory
# sudo cp src/*.hpp $INCLUDE_DIR
find . -name "*.hpp" -type f | while read -r file; do
    echo "Found: $file"
    sudo cp $file $INCLUDE_DIR
done

# Copy library binaries to library directory
sudo cp out/lib${LIB_NAME}.a $LIB_DIR

# Update cache if installing shared libraries
# sudo ldconfig

echo "Library and headers installed successfully."