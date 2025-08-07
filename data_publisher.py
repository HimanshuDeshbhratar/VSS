#!/usr/bin/env python3

"""
Simple data publisher for KUKSA databroker
This script publishes sample fuel data to your GM VSS signals
"""

import asyncio
import grpc
from kuksa.val.v1 import val_pb2
from kuksa.val.v1 import val_pb2_grpc
import time
import random

class DataPublisher:
    def __init__(self, server_address="127.0.0.1:55555"):
        self.server_address = server_address
        self.channel = None
        self.stub = None
        
    async def connect(self):
        """Connect to KUKSA databroker"""
        try:
            self.channel = grpc.aio.insecure_channel(self.server_address)
            self.stub = val_pb2_grpc.VALStub(self.channel)
            print(f"Connected to KUKSA databroker at {self.server_address}")
            return True
        except Exception as e:
            print(f"Failed to connect: {e}")
            return False
    
    async def publish_fuel_data(self):
        """Publish fuel level data"""
        # Simulate varying fuel levels between 20% and 90%
        fuel_level = random.uniform(20.0, 90.0)
        tank2_level = random.uniform(15.0, 85.0)
        
        # Create the update request
        updates = []
        
        # Fuel level for main tank
        fuel_update = val_pb2.EntryUpdate(
            entry=val_pb2.DataEntry(
                path="GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlPct",
                value=val_pb2.Datapoint(
                    uint32=int(fuel_level)
                )
            )
        )
        updates.append(fuel_update)
        
        # Fuel level for tank 2
        tank2_update = val_pb2.EntryUpdate(
            entry=val_pb2.DataEntry(
                path="GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.FI_FiltdDispTotFlLvlTnk2Pct",
                value=val_pb2.Datapoint(
                    uint32=int(tank2_level)
                )
            )
        )
        updates.append(tank2_update)
        
        # Create and send the request
        request = val_pb2.SetRequest(updates=updates)
        
        try:
            response = await self.stub.Set(request)
            print(f"Published: Fuel Level = {fuel_level:.1f}%, Tank2 = {tank2_level:.1f}%")
            return True
        except grpc.RpcError as e:
            print(f"Failed to publish data: {e}")
            return False
    
    async def run_continuous(self, interval=5):
        """Run continuous data publishing"""
        if not await self.connect():
            return
            
        print(f"Starting continuous data publishing every {interval} seconds...")
        print("Press Ctrl+C to stop")
        
        try:
            while True:
                await self.publish_fuel_data()
                await asyncio.sleep(interval)
        except KeyboardInterrupt:
            print("\nStopping data publisher...")
        finally:
            if self.channel:
                await self.channel.close()

async def main():
    publisher = DataPublisher()
    await publisher.run_continuous(interval=3)

if __name__ == "__main__":
    asyncio.run(main())
