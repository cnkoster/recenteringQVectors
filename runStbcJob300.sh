#!/bin/bash
source /cvmfs/alice.cern.ch/etc/login.sh

# Set up the environment using alienv
eval $(alienv printenv VO_ALICE@ROOT::v6-32-06-alice1-4)

# Define run number
part=${1}
iteration=$((${2} - 1))
run=${3}
finebins=${4}
period=${5}
outdir=${6}
aoddir=${7}
fileDir=${8}
# outdir=/data/alice/nkoster/alice/Analysis/ZDC/runCent/postProcess/Full_2024_PbPb_Pass1/LHC24ar/${run}
njobs=100

aod_file=${aoddir}/${run}/AO2D${iteration}.root

cd ${TMPDIR}
echo ${TMPDIR}

export INPUT_FILES_DIR=${fileDir}
#/LHC23${period}

if [ ! -d ${outdir} ]
    then
  mkdir -p ${outdir}
fi

cp ${INPUT_FILES_DIR}/recentering.C ${TMPDIR}

# First iteration
root -b -q "recentering.C(\"${outdir}/${run}\",\"${aod_file}\", ${run}, ${njobs}, ${part}, ${finebins})"

pwd
ls 

echo ${outdir}/${run}/

echo mv *.root ${outdir}/${run}/
mv *.root ${outdir}/${run}/

ls
