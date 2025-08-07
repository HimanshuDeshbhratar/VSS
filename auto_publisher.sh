#!/bin/bash

echo "Starting automated fuel data publisher..."

while true; do
    # Generate random fuel levels
    FUEL_LEVEL=$((RANDOM % 70 + 20))    # Random between 20-89
    TANK2_LEVEL=$((RANDOM % 70 + 15))   # Random between 15-84
    
    # Publish via databroker CLI
    docker run --rm --network kuksa ghcr.io/eclipse-kuksa/kuksa-databroker-cli:main --server Server:55555 --protocol kuksa.val.v1 publish "GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlPct" $FUEL_LEVEL
    
    docker run --rm --network kuksa ghcr.io/eclipse-kuksa/kuksa-databroker-cli:main --server Server:55555 --protocol kuksa.val.v1 publish "GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlTnk2Pct" $TANK2_LEVEL
    
    echo "Published: Main Tank = ${FUEL_LEVEL}%, Tank2 = ${TANK2_LEVEL}%"
    
    # Wait 5 seconds
    sleep 5
done
