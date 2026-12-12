#!/bin/bash
#######################################################################################
# Procompilation script: Updates CMakeLists file to current state of sourcefiles
#######################################################################################
#0. Backup current CMakeLists.txt:
cp CMakeLists.txt CMakeLists_preprecomp.txt 
# 1. find the name of the source file with the int main() function: 
mainfiles=($(grep -rlE '^ *int  *main *\(.*' *.cpp))
Nmain=${#mainfiles[@]}

# for each mainfile: find all imported modules
for ((i=0; i<Nmain; i++)); do
  echo "${mainfiles[$i]}: "
  echo '    '${mainfiles[$i]} > temp/tempcpp_${mainfiles[$i]}.txt
  >temp/tempcppm_${mainfiles[$i]}.txt
  imported_modules=($(grep -E '^ *import  *' ${mainfiles[$i]} | 
                    sed -n 's/import //p' | 
                    sed -n 's/;//p'))
  #echo ${imported_modules[@]}
  
  # for each module: find .cppm and _impl.cpp files
  Nmod=${#imported_modules[@]}
  for ((j=0; j<Nmod; j++)); do
    echo "  module: ${imported_modules[$j]}: "
    # Find .cppm:
    cppmfile=$(grep -rlE '^ *export +module +'${imported_modules[$j]}' *.*' *.cppm)
    # Find _impl.cpp files:
    cppfiles=($(grep -rlE '^ *module +'${imported_modules[$j]}' *.*' *.cpp))
    # Print found filenames: 
    echo "    .cppm file: $cppmfile"
    echo "    .cpp files: ${cppfiles[@]}"
    
    # Write .cpp files to temp-file
    cppstr=${cppfiles[0]} # Does not support multiple .cpp files per module atm. To be implemented
    echo -e '    '$cppstr >> temp/tempcpp_${mainfiles[$i]}.txt
    # Write .cpm file to temp-file
    echo '            '$cppmfile >> temp/tempcppm_${mainfiles[$i]}.txt
  done
  
  # Ensure the .cppm file and _impl.cpp files are included in the CMakeLists.txt file
  # Get line number of current main-file: 
  if ! grep -qn ${mainfiles[$i]} CMakeLists.txt 
  then # No matches found in CMakeLists.txt: Add new "add_executable" section
    # Make sure the application name is not taken already: 
    mynewapp=myapp$(($i+10))
    echo "No matches found in CMakeLists.txt: creating add_executable() and target_source()"
    # Create new executable-section in temp-file
    echo "add_executable($mynewapp" > temp/exec_${mainfiles[$i]}.txt
    cat temp/tempcpp_${mainfiles[$i]}.txt >> temp/exec_${mainfiles[$i]}.txt
    echo ")" >> temp/exec_${mainfiles[$i]}.txt 
    echo "target_sources($mynewapp " >> temp/exec_${mainfiles[$i]}.txt
    echo "    PUBLIC" >> temp/exec_${mainfiles[$i]}.txt 
    echo "        FILE_SET CXX_MODULES " >> temp/exec_${mainfiles[$i]}.txt
    echo "        FILES " >> temp/exec_${mainfiles[$i]}.txt
    cat temp/tempcppm_${mainfiles[$i]}.txt >> temp/exec_${mainfiles[$i]}.txt
    echo ")" >> temp/exec_${mainfiles[$i]}.txt 
    # Write exec-file content into CMakeLists.txt: 
    startlineNr=$(grep -m 1 -n 'add_executable(' CMakeLists.txt | grep -oE '^[0-9]+')
    sed $(($startlineNr-1))'r temp/exec_'${mainfiles[$i]}'.txt' CMakeLists.txt > CMakeLists_new.txt
    # Replace old CMakeLists file with the updated one
    rm CMakeLists.txt
    mv CMakeLists_new.txt CMakeLists.txt
    
  else # main-file found in CMakeLists.txt: update list of sourcefiles
    echo "Matching main-file found in CMakeLists.txt: updating sourcefile lists"
    echo ${mainfiles[$i]}
    mainLineNr=$(grep -n ${mainfiles[$i]} CMakeLists.txt | grep -oE '^[0-9]+')
    
    # Find add_executable line above mainLineNr:
    add_execNr=$(head -n+$mainLineNr CMakeLists.txt | grep -n 'add_executable' | tail -n 1 | grep -oE '^[0-9]+')
    startlineNr=$(($add_execNr+1))
    #echo "Start of section: $startlineNr"
    endlineNr=$(tail -n+$startlineNr CMakeLists.txt | grep -m 1 -n ')' | grep -oE '^[0-9]+')
    endlineNr=$(($startlineNr+$endlineNr-2))
    #echo "End of section: $endlineNr"
    
    # Add _impl.cpp files to add_executable section:       
    sed $startlineNr','$endlineNr'd' CMakeLists.txt | sed $(($startlineNr-1))'r temp/tempcpp_'${mainfiles[$i]}'.txt' > CMakeLists_new.txt
    # Add .cppm files to target_sources section: 
    appname=$(sed -n $add_execNr'p' CMakeLists_new.txt | grep -o '(.*')
    targ_srcNr=$(tail -n+$add_execNr CMakeLists_new.txt | grep -m 1 -n 'target_sources'$appname | grep -oE '^[0-9]+')
    targ_srcNr=$(($targ_srcNr+$add_execNr-1))
    #echo $targ_srcNr
    fileslineNr=$(tail -n+$targ_srcNr CMakeLists_new.txt | grep -m 1 -n 'FILES' | grep -oE '^[0-9]+')
    #echo $fileslineNr
    fileslineNr=$(($targ_srcNr+$fileslineNr-1))
    startlineNr=$(($fileslineNr+1))
    endlineNr=$(tail -n+$startlineNr CMakeLists_new.txt | grep -m 1 -n ')' | grep -oE '^[0-9]+')
    endlineNr=$(($startlineNr+$endlineNr-2))
    #echo $startlineNr
    #echo $endlineNr
    sed $startlineNr','$endlineNr'd' CMakeLists_new.txt | sed $(($startlineNr-1))'r temp/tempcppm_'${mainfiles[$i]}'.txt' > CMakeLists_new2.txt
    # Replace old CMakeLists file with the updated one
    rm CMakeLists.txt CMakeLists_new.txt
    mv CMakeLists_new2.txt CMakeLists.txt
  fi
done

