#!/bin/bash
ccdbDir=${1}
for run in 544614 544640 544674 544754 544767 544652 544653 544672 544692 544693 544694 544696 544739 544742

do
    input_file="RunDurations/run_duration_${run}.txt"

    if [[ ! -f $input_file ]]; then
        echo "Error: Input file '${input_file}' not found!"
        exit 1
    fi

    ccdbFile=LHC23/OutCorrections_${run}_zzm.root

     if [[ ! -f $ccdbFile ]]; then
        echo "Error: CCDB file '${ccdbFile}' not found!"
        continue 
    fi

    host="alice-ccdb.cern.ch"
  

        # Skip the first line (header)
        tail -n +2 "$input_file" | while read -r run start end; do
            # Print the values or process them as needed
            echo "Run: $run, Start Time: $start, End Time: $end"
            o2-ccdb-upload --host ${host} -p ${ccdbDir} -f ${ccdbFile} -k "ccdb_object" --starttimestamp ${start} --endtimestamp ${end}
        done
done


# For energy and vmean histos!! All runs available in histos! 
#LHC23zzh 544095-544124: 1696527167467 1696579335154
# for mode in "Energy" "vmean"
# do
# o2-ccdb-upload --host ${host} -p Users/c/ckoster/ZDC/LHC23_zzh_pass4/${mode}/ -f Calibration_constants_${mode}.root -k "ccdb_object" --starttimestamp 1696527167467 --endtimestamp 1696579335154
# done

# For energy and vmean histos!! All runs available in histos! 
#LHC23zzh 544095-544124: 1696527167467 1696579335154

# o2-ccdb-upload --host "alice-ccdb.cern.ch" -p Users/c/ckoster/ZDC/LHC23_zzh_pass4/meanQQ/ -f Weights_LHC23zzh_pass4.root -k "qAqCXY" --starttimestamp 1696527167467 --endtimestamp 1696579335154
# o2-ccdb-upload --host "alice-ccdb.cern.ch" -p Users/c/ckoster/ZDC/LHC23_zzh_pass4/SPPlaneRes/ -f Weights_LHC23zzh_pass4.root -k "hFullEvPlaneRes" --starttimestamp 1696527167467 --endtimestamp 1696579335154
