#!/bin/bash

set -e

cd ~/Metodos/trabajo/generatorExample

cp veto.rml veto_before_angle_scan.rml
cp launchSim.sh launchSim_before_angle_scan.sh

# Simulación angular ligera
sed -i 's/export SEVENTS=.*/export SEVENTS=1000/g' launchSim.sh
sed -i 's/maxStepSize="[0-9.]*mm"/maxStepSize="10mm"/g' veto.rml

rm -f angle_scan_files.txt

run_angle () {
    angle=$1
    direction=$2

    echo "========================================"
    echo "Running angle ${angle} deg"
    echo "Direction = ${direction}"
    echo "========================================"

    python3 - << EOF
from pathlib import Path
import re

p = Path("veto.rml")
txt = p.read_text()

newdir = "${direction}"

pattern = r'(<if condition="\\$\\{GENERATOR\\}==CosmicMuons">.*?<source use="Cosmics" direction=")[^"]+(" filename="cosmics\\.root")'

txt = re.sub(pattern, r'\g<1>' + newdir + r'\2', txt, flags=re.S)

p.write_text(txt)
EOF

    ./launchSim.sh CosmicMuons > sim_angle_${angle}.log 2>&1

    newfile=$(ls -t Run*_restG4_CosmicMuons*.root | head -n 1)
    echo "${angle} deg : ${newfile}" >> angle_scan_files.txt
}

run_angle 0  "(0,-1,0)"
run_angle 15 "(0,-0.965926,-0.258819)"
run_angle 30 "(0,-0.866025,-0.5)"
run_angle 45 "(0,-0.707107,-0.707107)"

cp veto_before_angle_scan.rml veto.rml
cp launchSim_before_angle_scan.sh launchSim.sh

echo "Angle scan finished."
cat angle_scan_files.txt
