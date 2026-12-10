# Smart Traffic Controlling System

A menu-driven C program that simulates a four-way intersection. It models traffic with vehicle IDs entered at the console and allows the operator to simulate a priority vehicle on any approach.

## How signal selection works

- Each approach (north, south, east, and west) stores vehicle IDs in a fixed-size FIFO queue.
- In a normal cycle, the controller selects the approach with the longest queue, calculates a timing value from its length, and prints which vehicles pass. Ties resolve in north, south, east, west order.
- When a priority flag is set, the controller serves that approach first and clears the flag. It checks ambulances, VIP convoys, army vehicles, and firefighting vehicles in that order.

## Build and run

Run these commands from the repository directory using a C11 compiler.

On Linux or macOS:

```sh
cc -std=c11 -Wall -Wextra SCTS.c -o scts
./scts
```

On Windows with GCC:

```powershell
gcc -std=c11 -Wall -Wextra SCTS.c -o scts.exe
.\scts.exe
```

## Try a sample cycle

1. Choose **Add Vehicles** (`1`) and add IDs `101` and `102` to north (`1`), then add ID `201` to south (`2`).
2. Choose **Display road** (`3`) to see all four queues.
3. Choose **Control signal** (`2`). North receives green and vehicles `101` and `102` pass in that order.
4. Choose **Activate sensors/camera** (`4`), select south (`2`), and flag an ambulance (`1`). Choose **Control signal** again to see the priority path.

## Simulation limits

Sensor events are manual menu inputs. The controller prints timing values and signal decisions without waiting in real time. Each approach has 20 array slots, and used slots are not reclaimed within a run.

[Read the source code](SCTS.c)
