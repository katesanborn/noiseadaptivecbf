# noiseadaptivecbf launch files

| File | Runs | Noise level | Use it to |
|------|------|-------------|-----------|
| [`noiseadaptivecbf.launch`](#on-the-car) | On the car (Toyota RAV4, hardware in the loop) | Whatever you publish on `/sigma_s`. No noise until you publish. | Drive the controller with noise you control during the run, for example stepping it up partway through. |
| [`noiseadaptivecbf_fixed.launch`](#on-the-car) | On the car (Toyota RAV4, hardware in the loop) | Fixed by the `sigma_s` argument (default 0.25 m) | Drive the controller with one noise level for the whole run. |
| [`noiseadaptivecbf_Docker.launch`](#noiseadaptivecbf_dockerlaunch-simulation) | In the Docker simulation | Fixed by the `sigma_s` argument (default 0.25 m) | Test the same controller chain against a recorded lead-car profile and a simulated ego car. |

All three files run the same four-stage controller chain:

1. **`whitenoisemaker`** adds Gaussian noise to the gap and relative velocity measurements.
2. **`adaptivekalmanfilter`** filters the noisy measurements and estimates their uncertainty (`p_matrix`).
3. **`cruisecontrol`** computes a nominal acceleration that tracks the set speed (`cmd_accel_pre`).
4. **`noiseadaptivecbf`** limits that acceleration so that the following gap stays safe, with a margin that grows with the filter's uncertainty (`cmd_accel`).

The files differ in where the measurements come from and where `cmd_accel` goes.

In the diagrams, boxes are nodes and arrow labels are topics. Dashed arrows
are feedback loops or side channels.

## Packages used

Each package's README lists its topics, units and rates.

| Package | Used in | Role | Repository |
|---------|---------|------|------------|
| `noiseadaptivecbf` | All | CBF safety filter (this package) | [katesanborn/noiseadaptivecbf](https://github.com/katesanborn/noiseadaptivecbf) |
| `adaptivekalmanfilter` | All | Adaptive Kalman filter | [katesanborn/adaptivekalmanfilter](https://github.com/katesanborn/adaptivekalmanfilter) |
| `cruisecontrol` | All | Nominal set-speed controller | [katesanborn/cruisecontrol](https://github.com/katesanborn/cruisecontrol) |
| `whitenoisemaker` | All | Adds measurement noise | [katesanborn/whitenoisemaker](https://github.com/katesanborn/whitenoisemaker) |
| `subtractor` | All | Subtracts two topics (`diff = in1 − in2`) | [jmscslgroup/subtractor](https://github.com/jmscslgroup/subtractor) |
| `can_to_ros` | Car | Vehicle interface, CAN decoding, safety checks, bag recording | [jmscslgroup/can_to_ros](https://github.com/jmscslgroup/can_to_ros) |
| `carcomplexsimulink` | Simulation | Ego-car vehicle model | [jmscslgroup/carcomplexsimulink](https://github.com/jmscslgroup/carcomplexsimulink) |
| `odometer` | Simulation | Integrates speed into position | [jmscslgroup/odometer](https://github.com/jmscslgroup/odometer) |
| `rostopic`, `rosbag` | All / Simulation only | Constant publishers; bag replay | Part of ROS ([rostopic](http://wiki.ros.org/rostopic), [rosbag](http://wiki.ros.org/rosbag)) |

---

## On the car

`noiseadaptivecbf.launch` and `noiseadaptivecbf_fixed.launch` start the same
nodes with the same wiring. They differ only in where the noise level
`/sigma_s` comes from:

| File | Source of `/sigma_s` |
|------|----------------------|
| `noiseadaptivecbf.launch` | Nothing in the file. You publish it yourself. |
| `noiseadaptivecbf_fixed.launch` | `sigma_s_publisher`, which publishes the `sigma_s` argument at 10 Hz. |

Both files need a Toyota RAV4 whose `can_to_ros` package was generated from
its VIN by `regenerateCanToRos.sh`. Only the RAV4 configuration publishes
every input the chain needs.

### Setting the noise level

`whitenoisemaker` uses the most recent value on `/sigma_s`, in m. It keeps
that value until a new one arrives. Before the first message arrives, the
value is 0, so the measurements pass through with no noise. Keep `sigma_s`
at or below 1.0 m: above about 1.25 m, the Kalman filter's 7 m lead-change
check starts resetting on noise alone.

**Fixed noise (`noiseadaptivecbf_fixed.launch`):**

```bash
roslaunch noiseadaptivecbf noiseadaptivecbf_fixed.launch sigma_s:=0.5 beta:=2.0
```

**Noise you publish yourself (`noiseadaptivecbf.launch`):**

```bash
roslaunch noiseadaptivecbf noiseadaptivecbf.launch beta:=2.0
```

Then, from another terminal on the car, publish a noise level whenever you
want to change it:

```bash
rostopic pub -1 /sigma_s std_msgs/Float64 "data: 0.5"    # set the noise to 0.5 m
rostopic pub -1 /sigma_s std_msgs/Float64 "data: 1.0"    # step it up to 1.0 m
rostopic pub -1 /sigma_s std_msgs/Float64 "data: 0.0"    # turn the noise off
```

A single message is enough, because the node keeps the last value it
received. You can also publish from a script or a bag to follow a planned
noise profile. The bag recording includes `/sigma_s`, so the noise level at
each moment of the run is saved along with the results.

### Node graph

All nodes run in the root namespace. The `/sigma_s` source is
`sigma_s_publisher` in `noiseadaptivecbf_fixed.launch`, and you in
`noiseadaptivecbf.launch`.

```mermaid
flowchart LR
    VI["vehicle_interface<br/>(can_to_ros)"]
    SUBS["subs<br/>(can_to_ros)"]
    OFF["rostopic_offset"]
    SUB["subtractor_extra_space"]
    SIG(["sigma_s_publisher (_fixed)<br/>or you (rostopic pub)"])
    WN["whitenoisemaker_node"]
    KF["adaptivekalmanfilter_node"]
    CC["cruisecontrol"]
    CBF["noiseadaptivecbf"]
    DIS["cut_in_disengager<br/>(can_to_ros)"]

    VI -->|"/car/can/raw"| SUBS
    SUBS -->|"/lead_dist"| SUB
    OFF -->|"/lead_dist_offset"| SUB
    SUB -->|"/lead_dist_extra"| WN
    SUBS -->|"/rel_vel"| WN
    SIG -->|"/sigma_s"| WN
    WN -->|"/noise/lead_dist<br/>/noise/rel_vel"| KF
    SUBS -->|"/car/state/vel_x"| KF
    VI -->|"/car/libpanda/controls_allowed"| KF
    KF -->|"/kalman/vel_x"| CC
    SUBS -->|"/acc/set_speed"| CC
    CC -->|"/cmd_accel_pre"| CBF
    KF -->|"/kalman/lead_dist<br/>/kalman/vel_x<br/>/kalman/rel_vel<br/>/p_matrix"| CBF
    CBF -->|"/cmd_accel"| DIS
    CBF -.->|"/cmd_accel"| KF
    DIS -->|"/car/cruise/accel_input"| VI
    DIS -.->|"/car/hud/cruise_cancel_request"| VI
```

`rosbag_record.sh` is not shown. It records every topic except `/car/can/raw`.

### Nodes

| Node | Package | Role |
|------|---------|------|
| `vehicle_interface` | `can_to_ros` | Talks to the car through libpanda. Publishes raw CAN frames and `/car/libpanda/controls_allowed` (Bool, at 1 Hz and on every change), and sends `/car/cruise/accel_input` to the car's cruise controller. Respawns 2 s after a crash. |
| `subs` | `can_to_ros` | Decodes `/car/can/raw` into topics (see [Inputs from the car](#inputs-from-the-car)). Runs only when `hwil:=true`. |
| `rostopic_offset` | `rostopic` | Publishes the constant `offset_value` on `/lead_dist_offset`, at `offset_rate` Hz. |
| `subtractor_extra_space` | `subtractor` | Publishes `/lead_dist_extra = /lead_dist − /lead_dist_offset`. This makes the controller act as if the car is `offset_value` m closer than it really is. |
| `sigma_s_publisher` | `rostopic` | **`noiseadaptivecbf_fixed.launch` only.** Publishes the `sigma_s` argument on `/sigma_s` at 10 Hz. |
| `whitenoisemaker_node` | `whitenoisemaker` | Adds noise with standard deviation `/sigma_s` (m) to the gap, and `0.3·sigma_s` (m/s) to the relative velocity. Publishes at 10 Hz. |
| `adaptivekalmanfilter_node` | `adaptivekalmanfilter` | Filters the noisy gap, the ego speed and the noisy relative velocity, and publishes the estimates and P, Q and R at 20 Hz. Resets on a `controls_allowed` edge, or when the gap jumps by more than 7 m. |
| `cruisecontrol` | `cruisecontrol` | Nominal controller: `0.8·(set_speed − kalman/vel_x)`, saturated to [−3, 1.5] m/s². Publishes at 20 Hz. |
| `noiseadaptivecbf` | `noiseadaptivecbf` | CBF safety filter. Publishes `/cmd_accel` and two debug topics at 20 Hz. Runs only when `hwil:=true` and `readonly:=false`. |
| `cut_in_disengager` | `can_to_ros` (from `safety_checks.launch`) | Passes `/cmd_accel` through to `/car/cruise/accel_input`. Marked `required`: if it exits, the whole launch shuts down. |
| `bashscript2` | `can_to_ros` (`rosbag_record.sh`) | Waits for `/car/panda/gps_active`, then records a bag of every topic except `/car/can/raw` (see the `hwil` argument below for where). |

### Inputs from the car

`subs` publishes these from the CAN bus. Units are as published, after the
code generator converts `kph` signals to m/s.

| Topic | Type | Units | Notes |
|-------|------|-------|-------|
| `/lead_dist` | `std_msgs/Float64` | m | Radar gap to the lead car. Reads 252 when no lead car is detected. |
| `/rel_vel` | `std_msgs/Float64` | m/s | Lead speed − ego speed. |
| `/car/state/vel_x` | `std_msgs/Float64` | m/s | Ego speed. |
| `/acc/set_speed` | `std_msgs/Int16` | m/s | ACC set speed, rounded down to a whole m/s (up to 1 m/s below the dash value). |

### Arguments

| Argument | Default | Description |
|----------|---------|-------------|
| `description` | `noiseadaptivecbf_test` | Suffix for the bag file name. |
| `sigma_s` | 0.25 | **`noiseadaptivecbf_fixed.launch` only.** Standard deviation of the noise added to the gap, in m. Keep it at or below 1.0 m. `noiseadaptivecbf.launch` has no `sigma_s` argument, so passing `sigma_s:=…` to it does not set the noise. |
| `beta` | 2.0 | Sets the `/beta` parameter: the CBF's uncertainty multiplier. |
| `offset_value` | 5.0 | Safety offset subtracted from the radar gap, in m. |
| `offset_rate` | 10.0 | Publish rate of the offset, in Hz. |
| `hwil` | true | With `true`, runs `subs` and the CBF, and records the bag to `/var/panda/CyverseData/JmscslgroupData/bagfiles/<date>/`. With `false`, neither node runs, nothing publishes `/cmd_accel`, and the bag goes to `~/.ros/<date>/`. |
| `readonly` | false | With `true`, the CBF does not run, so nothing publishes `/cmd_accel`. |
| `margin`, `use_margin`, `vsl_hwil_test` | — | Declared but unused. |

### Notes

- **Effective standstill distance.** The CBF's 15 m standstill distance
  applies to `/lead_dist_extra`. With the 5 m offset, it corresponds to
  about 20 m of real gap.
- **No lead car.** A gap of 252 m (247 m after the offset) makes the CBF
  inactive, so `cruisecontrol` tracks the set speed. Losing or picking up a
  lead car also resets the Kalman filter.
- **Cut-in detection is off.** `cut_in_disengager` listens for cut-ins on
  `/lead_dist_869`, which the generated `subs` does not publish. It still
  forwards `/cmd_accel` to the car, but it never triggers a cut-in disengage.
  This is a can_to_ros limitation, not a problem in these launch files.
- **Startup.** Until the first measurements arrive, the CBF sees a gap of
  0 m and commands braking. This lasts only until the Kalman filter resets on
  its first `lead_dist` message.

---

## `noiseadaptivecbf_Docker.launch` (simulation)

```bash
roslaunch noiseadaptivecbf noiseadaptivecbf_Docker.launch sigma_s:=0.5 set_speed:=30
```

This file replays a real lead-car speed profile from `/ros/catkin_ws/test.bag`,
starting 370 s into the bag and running for 300 s. It simulates the ego car
with a vehicle model, and builds the "sensor" measurements from the two cars'
positions and speeds. Both cars move along one axis. The lead car starts at
20 m, and the ego car starts at 0 m with a speed of 1 m/s.

### Node graph

The simulation nodes run in the `/leadcar` and `/egocar` namespaces. Topics
inside `/egocar` are written without the prefix (for example `cmd_accel` is
`/egocar/cmd_accel`).

```mermaid
flowchart LR
    BAG["rosbag_player<br/>(test.bag)"]

    subgraph leadcar ["/leadcar"]
        ODO["odometer_leadcar"]
    end

    subgraph egocar ["/egocar"]
        CAR["carcomplexsimulink_node"]
        SR["subtractor_relvel"]
        SO["subtractor_odom"]
        SIG["sigma_s_publisher"]
        WN["whitenoisemaker_node"]
        KF["adaptivekalmanfilter_node"]
        SSP["set_speed_publisher"]
        CC["cruisecontrol_node"]
        CBF["noiseadaptivecbf_node"]
    end

    BAG -->|"/leadcar/car/state/vel_x"| ODO
    BAG -->|"/leadcar/car/state/vel_x"| SR
    BAG -->|"car/libpanda/controls_allowed"| KF
    ODO -->|"/leadcar/odom_x"| SO
    CAR -->|"odom_x"| SO
    CAR -->|"car/state/vel_x"| SR
    CAR -->|"car/state/vel_x"| KF
    SO -->|"lead_dist"| WN
    SR -->|"rel_vel"| WN
    SIG -->|"sigma_s"| WN
    WN -->|"noise/lead_dist<br/>noise/rel_vel"| KF
    KF -->|"kalman/vel_x"| CC
    SSP -->|"acc/set_speed"| CC
    CC -->|"cmd_accel_pre"| CBF
    KF -->|"kalman/lead_dist<br/>kalman/vel_x<br/>kalman/rel_vel<br/>p_matrix"| CBF
    CBF -->|"cmd_accel"| CAR
    CBF -.->|"cmd_accel"| KF
```

### Nodes

| Node | Package | Role |
|------|---------|------|
| `rosbag_player` | `rosbag` | Replays `/car/state/vel_x` as the lead car's speed (`/leadcar/car/state/vel_x`), and replays `/car/libpanda/controls_allowed` into `/egocar/car/libpanda/controls_allowed`, so engage and disengage events from the real drive reset the filter. |
| `odometer_leadcar` | `odometer` | Integrates the lead car's speed into its position, `/leadcar/odom_x`. Starts from the `/leadcar/x0` parameter (20 m). |
| `carcomplexsimulink_node` | `carcomplexsimulink` | Ego-car vehicle model. Takes `cmd_accel` and publishes speed (`car/state/vel_x`) and position (`odom_x`) at 20 Hz. Its initial state comes from the parameters `/egocar/v0` (1 m/s) and `/egocar/x0` (0 m). It also publishes `front_x` and `rear_x`, which nothing uses. |
| `subtractor_relvel` | `subtractor` | True relative velocity: `rel_vel = /leadcar/car/state/vel_x − car/state/vel_x`. |
| `subtractor_odom` | `subtractor` | True gap: `lead_dist = /leadcar/odom_x − odom_x`. |
| `sigma_s_publisher` | `rostopic` | Publishes the `sigma_s` argument at 10 Hz. |
| `whitenoisemaker_node` | `whitenoisemaker` | Adds noise to the true gap and relative velocity. |
| `adaptivekalmanfilter_node` | `adaptivekalmanfilter` | Filters the noisy measurements. The ego speed input is the simulator's speed, with no noise added. |
| `set_speed_publisher` | `rostopic` | Publishes the `set_speed` argument on `acc/set_speed` at 10 Hz. |
| `cruisecontrol_node` | `cruisecontrol` | Nominal controller. |
| `noiseadaptivecbf_node` | `noiseadaptivecbf` | CBF safety filter. Its `cmd_accel` drives the simulated ego car directly. |

### Arguments

| Argument | Default | Description |
|----------|---------|-------------|
| `sigma_s` | 0.25 | Standard deviation of the noise added to the gap, in m. Keep it at or below 1.0 m. |
| `set_speed` | 45 | Cruise set speed, in whole m/s. 45 m/s is about 100 mph; on the car, typical values are 25–31. |
| `wait_prefix` | waits for `/leadcar/car/state/vel_x` | Holds the simulation nodes until the bag starts publishing. This keeps them from running while `rosbag play` seeks into the bag. Pass `wait_prefix:=""` to start immediately. |
| `bagfileout` | `/ros/catkin_ws/noiseadaptivecbf` | Output prefix for a bag. The recorder node is commented out, so nothing is recorded by default. To record, uncomment it or run `rosbag record -a -o /ros/catkin_ws/noiseadaptivecbf` yourself. |

### Notes

- **No safety offset.** Unlike the car launch files, this file does not apply
  the 5 m offset, so the CBF acts on the true gap.
- **`beta` is not set.** The CBF reads `/egocar/beta`, finds nothing, and
  uses its default of 2.0. To change it, add
  `<param name="beta" value="..."/>` inside the `egocar` group.
- **The noise level is a topic, not a parameter.** `whitenoisemaker` reads it
  from the `/egocar/sigma_s` topic, which `sigma_s_publisher` publishes from
  the `sigma_s` argument at 10 Hz. To change it while the simulation runs,
  first stop the publisher with `rosnode kill /egocar/sigma_s_publisher`,
  because it would overwrite any other value within 0.1 s. Then publish your
  own value on `/egocar/sigma_s`. `rosparam set` has no effect. The only parameters
  the simulation nodes read are `x0`, `v0` and `L` (`carcomplexsimulink`),
  `x0` (`odometer`) and `beta` (`noiseadaptivecbf`).
- **Gap measured between positions.** `lead_dist` is the difference between
  the two cars' odometry positions, with no correction for car length.
- **Bag file.** The bag `/ros/catkin_ws/test.bag` must exist inside the
  container. The `-s 370 -u 300` arguments on `rosbag_player` set the start
  time and duration.
