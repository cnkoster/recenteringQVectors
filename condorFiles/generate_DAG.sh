#!/bin/bash

# Check for at least one argument
if [ "$#" -lt 1 ]; then
    echo "Usage: <WORKDIR> <AODDIR> [runnumber runnumber ...]"
    echo "  - Working directory: /data/alice/nkoster/alice/Analysis/ZDC/runCent/postProcess/<WORKDIR>"
    echo "  - AO2D directory: /dcache/alice/nkoster/PhD/q-vectors/<AODDIR>"
else

WORKDIR=/data/alice/nkoster/alice/Analysis/ZDC/runCent/postProcess/$1
shift
AODDIR=/dcache/alice/nkoster/PhD/q-vectors/$1
shift

scriptdir=/data/alice/nkoster/alice/Analysis/ZDC/runCent/postProcess/scriptsRecentering

echo "You are generating DAG files in ${WORKDIR}/<RUNNUMBER>/ "
echo "You are using AOD files from ${AODDIR}/<RUNNUMBER>/"

# Loop over all RUNNUMBER values passed as arguments
for RUNNUMBER in "$@";
do
DAG_FILE="runRecentering_${RUNNUMBER}.dag"  # Output DAG filename
workdir="${WORKDIR}/${RUNNUMBER}"  # Working directory for this run
aoddir="${AODDIR}/${RUNNUMBER}"  # AOD directory for this run
# Create the DAG file
cat << EOF > $DAG_FILE
VARS ALL_NODES RUNNUMBER="$RUNNUMBER" WORKDIR="$workdir" AODDIR="$aoddir"
EOF

generate_iteration() {
    ITER=$1
    STEP=$2
    FINEBINS=$3
    PREV_MERGE=$4

    # Add iteration header
    echo "" >> $DAG_FILE
    echo "# +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+- Iteration $ITER +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+" >> $DAG_FILE
    echo "" >> $DAG_FILE

    echo "# ----------------------------------- step 0 -----------------------------------" >> $DAG_FILE
    echo "JOB I${ITER}S0_${RUNNUMBER} ${scriptdir}/recentering_onejob.sub" >> $DAG_FILE
    echo "VARS I${ITER}S0_${RUNNUMBER} ITER=\"$ITER\" FINEBINS=\"$FINEBINS\"" >> $DAG_FILE
    echo "JOB I${ITER}S0merge_${RUNNUMBER} ${scriptdir}/merge.sub" >> $DAG_FILE
    echo "VARS I${ITER}S0merge_${RUNNUMBER} ITER=\"$ITER\" STEP=\"0\" " >> $DAG_FILE
    echo "PARENT I${ITER}S0_${RUNNUMBER} CHILD I${ITER}S0merge_${RUNNUMBER}" >> $DAG_FILE

    # Create dependencies if not the first iteration
    if [ ! -z "$PREV_MERGE" ]; then
        echo "PARENT $PREV_MERGE CHILD I${ITER}S0_${RUNNUMBER}" >> $DAG_FILE
    fi

    for STEP in {1..5}; do
        echo "# ----------------------------------- step $STEP -----------------------------------" >> $DAG_FILE
        echo "JOB I${ITER}S${STEP}_${RUNNUMBER} ${scriptdir}/recentering_subjobs.sub" >> $DAG_FILE
        echo "VARS I${ITER}S${STEP}_${RUNNUMBER} ITER=\"$ITER\" FINEBINS=\"$FINEBINS\"" >> $DAG_FILE
        echo "JOB I${ITER}S${STEP}merge_${RUNNUMBER} ${scriptdir}/merge.sub" >> $DAG_FILE
        echo "VARS I${ITER}S${STEP}merge_${RUNNUMBER} ITER=\"$ITER\" STEP=\"$STEP\"" >> $DAG_FILE
        echo "PARENT I${ITER}S$((STEP-1))merge_${RUNNUMBER} CHILD I${ITER}S${STEP}_${RUNNUMBER}" >> $DAG_FILE
        echo "PARENT I${ITER}S${STEP}_${RUNNUMBER} CHILD I${ITER}S${STEP}merge_${RUNNUMBER}" >> $DAG_FILE
    done

    echo "# End of Iteration $ITER" >> $DAG_FILE
}

# Generate DAG structure for 5 iterations
generate_iteration 1 1 50 ""
generate_iteration 2 2 50 "I1S5merge_${RUNNUMBER}"
generate_iteration 3 3 50 "I2S5merge_${RUNNUMBER}"
generate_iteration 4 4 100 "I3S5merge_${RUNNUMBER}"
generate_iteration 5 5 100 "I4S5merge_${RUNNUMBER}"

echo "DAG file '$DAG_FILE' created successfully."

done

fi
