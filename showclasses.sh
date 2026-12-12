#!/bin/bash

#classlines=($(grep -rnE '^[^/]*class +' *.cpp* | sed 's/export  *//' | sed 's/class//' | sed 's/{//'))
grep -rnE '^[^/]*class +' *.cpp* | sed 's/export  *//' | sed 's/class//' | sed 's/{//'

# Note: to make the script include subfolders remove the "*.cpp*" part of the first grep 
# BUT: MAKE SURE you the build-folder is not a subfolder in your current directory because 
# otherwise you will get lots of matches from the cmake build-files!
