#!/bin/bash

iteration=$1
step=$2
run=$3
period=$4
workdir=$5
AODDIR=$6

# Merge output files
echo "==== Running merge.sh ===="  
echo "Arguments: $@"  
echo "Running as user: $(whoami)"  
echo "Current directory: $(pwd)"  
echo "Environment variables:"  


# aoddir=/dcache/alice/nkoster/PhD/q-vectors/LHC24${period}_pass1
# workdir="/data/alice/nkoster/alice/Analysis/ZDC/runCent/postProcess/Full_2024_PbPb_Pass1/LHC24${period}" 

source /cvmfs/alice.cern.ch/etc/login.sh 

# Set up the environment using alienv
eval $(alienv printenv VO_ALICE@ROOT::v6-32-06-alice1-4) 
# /cvmfs/alice.cern.ch/bin/alienv setenv VO_ALICE@ROOT::v6-32-06-alice1-4 -c 

if [ "${step}" -eq 5 ]; then   
    hadd -f  ${workdir}/${run}/outCorrelations_it${iteration}_step${step}.root $(ls ${workdir}/${run}/outCorrelations_it${iteration}_step${step}_ID*.root) 
    hadd -f  ${workdir}/${run}/AO2D${iteration}.root $(ls ${workdir}/${run}/AO2D${iteration}_ID*.root) 
    mv ${workdir}/${run}/AO2D${iteration}.root ${AODDIR}/${run}
elif [ "${step}" -eq 0 ]; then 
    cp ${workdir}/${run}/Calibration_constants_it${iteration}_step$((${step} + 1))_ID0.root ${workdir}/${run}/Calibration_constants_it${iteration}_step$((${step} + 1)).root 
    cp ${workdir}/${run}/outCorrelations_it${iteration}_step${step}_ID0.root ${workdir}/${run}/outCorrelations_it${iteration}_step${step}.root 
    cp ${workdir}/${run}/outCorrParams_it${iteration}_step${step}_ID0.root ${workdir}/${run}/outCorrParams_it${iteration}_step${step}.root   
else
    hadd -f ${workdir}/${run}/Calibration_constants_it${iteration}_step$((${step} + 1)).root $(ls ${workdir}/${run}/Calibration_constants_it${iteration}_step$((${step} + 1))_ID*.root) 
    hadd -f ${workdir}/${run}/outCorrelations_it${iteration}_step${step}.root $(ls ${workdir}/${run}/outCorrelations_it${iteration}_step${step}_ID*.root) 
fi 

echo "All jobs have completed and outputs have been merged..."  
echo "Merge script finished!"  

echo ls ${workdir}/${run}  
echo "remove unmerged output" 

rm ${workdir}/${run}/*_ID*.root
echo "Sould be nothing with _ID.root left! : "  
ls ${workdir}/${run}  
echo " --------> BYE <-------- "  
echo ""   