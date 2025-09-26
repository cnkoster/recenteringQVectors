#!/bin/bash

aliendir=${1} #Directory containing the AO2D.root files
runnumber=${2} #Run number
outdir={3} #Output directory

if [ ! -d ${outdir} ]
    then
  mkdir -p ${outdir}
fi

echo ${outdir} 


i=1
# Get the list of directories
alien_ls "alien://${aliendir}" | grep "0" | while read -r dir; do
    src="alien://${aliendir}/${dir}AO2D.root"
    target="file:${outdir}/${runnumber}/AO2D_${i}.root"

    # Check if AO2D.root exists in the directory
    if alien_ls "$src" > /dev/null 2>&1; then
        echo "Processing file: $src"
        # Copy the file
        alien_cp ${src} ${target}
        ((i++))
    else
        echo "Skipping: $src does not exist"
    fi
done

ll ${outdir}