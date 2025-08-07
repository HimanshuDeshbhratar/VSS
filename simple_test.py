#!/usr/bin/env python3
import sys
sys.path.append('.')

print("Testing simple value publishing...")

# Let's try a simple HTTP approach first
import requests
import json

# Try to publish via REST API if available
def test_rest_publish():
    try:
        url = "http://127.0.0.1:55555"  # Adjust if needed
        data = {
            "path": "GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlPct",
            "value": 75.5
        }
        response = requests.post(f"{url}/set", json=data)
        print(f"REST publish result: {response.status_code}")
    except Exception as e:
        print(f"REST approach failed: {e}")

if __name__ == "__main__":
    test_rest_publish()
