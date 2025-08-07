#!/usr/bin/env python3

import time
import random
from kuksa_client.grpc import VSSClient
from kuksa_client.grpc import Datapoint

def publish_fuel_data():
    """Publish fuel level data to KUKSA databroker"""
    
    # Connect to databroker
    client = VSSClient("127.0.0.1", 55555)
    client.connect()
    
    print("Connected to KUKSA databroker")
    print("Publishing fuel data...")
    
    try:
        while True:
            # Generate random fuel levels (20-90%)
            main_fuel_level = random.randint(20, 90)
            tank2_fuel_level = random.randint(15, 85)
            
            # Publish main fuel level
            client.set_current_values({
                "GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlPct": 
                    Datapoint(main_fuel_level)
            })
            
            # Publish tank 2 fuel level  
            client.set_current_values({
                "GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlTnk2Pct":
                    Datapoint(tank2_fuel_level)
            })
            
            print(f"Published: Main Tank = {main_fuel_level}%, Tank2 = {tank2_fuel_level}%")
            
            # Wait 3 seconds before next update
            time.sleep(3)
            
    except KeyboardInterrupt:
        print("\nStopping data publisher...")
    finally:
        client.disconnect()

if __name__ == "__main__":
    publish_fuel_data()
