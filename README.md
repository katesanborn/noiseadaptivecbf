# noiseadaptivecbf

A ROS 1 (catkin) package with one node: a safety filter for car following,
based on a control barrier function (CBF).

The node takes a nominal acceleration command and limits it so that the ego
car keeps a safe following gap. The safety bound is computed from
Kalman-filtered state estimates, and it is made more conservative as the
filter's uncertainty grows. This is what "noise-adaptive" refers to.

The C++ source was generated from the Simulink model `noiseadaptivecbf`
(model version 1.33, Simulink Coder R2025b). To change the controller, edit
the Simulink model and generate the code again. Changes made by hand to the
generated files are lost when the code is generated again.

## Node: `noiseadaptivecbf`

The default node name is `noiseadaptivecbf`.

### Subscribed topics

| Topic             | Type                         | Units | Description |
|-------------------|------------------------------|-------|-------------|
| `lead_dist`       | `std_msgs/Float64`           | m     | Estimated gap to the lead vehicle, `s`. |
| `car/state/vel_x` | `std_msgs/Float64`           | m/s   | Estimated ego speed, `v`. |
| `rel_vel`         | `std_msgs/Float64`           | m/s   | Estimated relative velocity, lead speed − ego speed, `v_r`. |
| `cmd_accel_pre`   | `std_msgs/Float64`           | m/s²  | Nominal acceleration command, `u_nom`. |
| `p_matrix`        | `std_msgs/Float64MultiArray` | m², (m/s)², (m/s)² | 3×3 covariance P of the state estimate `[s, v, v_r]`. Only the diagonal (`data[0]`, `data[4]`, `data[8]`) is used. |

The three state inputs and `p_matrix` are meant to come from the same
estimator, such as the `adaptivekalmanfilter` node (`kalman/lead_dist`,
`kalman/vel_x`, `kalman/rel_vel`, `p_matrix`).

### Published topics

All topics are published at **20 Hz**.

| Topic                                           | Type               | Units | Description |
|-------------------------------------------------|--------------------|-------|-------------|
| `cmd_accel`                                     | `std_msgs/Float64` | m/s²  | Safe acceleration command, saturated to [−3.0, 1.5]. |
| `noiseadaptivecbf_debug/cbf_active`             | `std_msgs/Int16`   | —     | 1 when `cmd_accel` differs from `cmd_accel_pre` (the CBF or the saturation changed the command), otherwise 0. |
| `noiseadaptivecbf_debug/uncertainty_adjustment` | `std_msgs/Float64` | m/s²  | Margin `m` subtracted from the CBF bound because of estimate uncertainty (see [Noise adaptation](#noise-adaptation)). |

All topic names are relative, so they resolve in the node's namespace and can
be remapped. Every publisher and subscriber uses a queue size of 1.

### Parameters

| Parameter | Type   | Default | Description |
|-----------|--------|---------|-------------|
| `beta`    | double | 2.0     | Uncertainty multiplier: the number of standard deviations of estimate uncertainty to guard against. 0 turns off the noise adaptation. |

`beta` is read with the node's public NodeHandle. It resolves to
`<namespace>/beta`, for example `/beta` when the node runs in the root
namespace. It is not the private `~beta`, so a parameter set at
`/<node name>/beta` is ignored.

The node reads `beta` from the parameter server on every step, so a change
takes effect immediately. If the parameter is missing, the node uses 2.0.

## Behavior

A ROS wall timer runs the node every 50 ms (20 Hz). At each step the node
reads the latest message on each subscribed topic. If no new message has
arrived since the last step, it keeps the last value it received. Before the
first message arrives, the value is 0. The node then computes and publishes
the outputs.

### Barrier function

The safe set is a time-gap rule with a standstill distance:

```
h = s − (τ·v + s_min)          τ = 2.0 s,  s_min = 15 m
```

Requiring `ḣ + α·h ≥ 0` with `α = 0.1 1/s`, together with `ṡ = v_r` and
`v̇ = u`, gives an upper bound on the acceleration:

```
u_max = ( v_r + α·h ) / τ  =  0.5 · ( 0.1·(s − 2v − 15) + v_r )
```

### Noise adaptation

The bound is computed from estimates, not true values. To account for this,
the node subtracts a margin. The margin is the standard deviation of each
estimate, taken from the diagonal of P, weighted by how strongly `u_max`
depends on that state, and scaled by `beta`:

```
m = beta · ( 0.05·√P_ss + 0.1·√P_vv + 0.5·√P_vrvr )
```

The weights are the sensitivities of `u_max`: how much `u_max` changes when
an estimate is off by one unit. Expanded, `u_max` is linear in the states:

```
u_max = 0.05·s − 0.1·v + 0.5·v_r − 0.75
```

So each weight is the size of one coefficient:

| State | Sensitivity of `u_max` (absolute value) | Equals | Value |
|-------|------------------------------------------|--------|-------|
| Gap `s`                  | ∂u_max/∂s   | α/τ | 0.05 1/s² |
| Ego speed `v`            | ∂u_max/∂v   | α   | 0.1 1/s |
| Relative velocity `v_r`  | ∂u_max/∂v_r | 1/τ | 0.5 1/s |

For example, an error of 1 m/s in `v_r` moves `u_max` by 0.5 m/s², ten times
as much as an error of 1 m in `s`.

With these units, `m` comes out in m/s². The node publishes `m` on
`noiseadaptivecbf_debug/uncertainty_adjustment`.

### Output

```
cmd_accel = clamp( min( u_nom , u_max − m ), −3.0, 1.5 )
```

When the nominal command is already safe, it passes through unchanged.
Otherwise the node replaces it with the robust bound.

### Tuning constants

| Constant | Value | Units |
|----------|-------|-------|
| Time gap `τ` | 2.0 | s |
| Standstill distance `s_min` | 15 | m |
| CBF rate `α` | 0.1 | 1/s |
| Uncertainty multiplier `beta` | 2.0 (default; ROS parameter) | — |
| Output limits | [−3.0, 1.5] | m/s² |

All except `beta` are fixed in the Simulink model.

### Notes

- **No lead vehicle.** When no lead car is detected, the Toyota radar
  reports a gap of 252 m. This makes `h` large, so the CBF is inactive and
  `cmd_accel_pre` passes through.
- **Startup.** Until the first `lead_dist` message arrives, `s = 0`, so
  `u_max` is negative and the node commands braking. Until the first
  `p_matrix` message arrives, `m = 0`.
- **When `cbf_active` reads 0.** The flag compares the output with
  `cmd_accel_pre`. It reads 0 whenever they are equal, including the case
  where both the bound and the nominal command are at the −3.0 limit.
- **Bad covariance fails open.** If a diagonal entry of P is negative or NaN,
  `m` becomes NaN and the node passes `cmd_accel_pre` through unchanged. A
  healthy filter never produces this.

## Build and run

```bash
cd ~/catkin_ws
catkin_make            # or: catkin build noiseadaptivecbf
source devel/setup.bash

rosrun noiseadaptivecbf noiseadaptivecbf
rosparam set /beta 3.0   # change the uncertainty multiplier while the node runs
```

Dependencies: `roscpp`, `std_msgs`.
