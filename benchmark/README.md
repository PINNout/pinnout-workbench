# Benchmark architecture
Usage:
``` bash
benchmark <problem> <config>
```

Example:
```
benchmark burgers configs/small.yaml
```

## Design decisions (TEMPORARY SECTION: REMOVE ONCE BUILT)

### Step
The training step function needs to have a generic signature so that it can be easily swapped and plugged into the exporter.
``` python
step(params, opt_state, batch) -> (params, opt_state, loss)
```
`loss` is the total loss (scalar).
We need to determine what goes in `batch`.
``` python
# ---- pinn loss -----------------------------------------------------------
batch = {
    "x_res": (N_res, d_in),   # collocation points inside the domain, where the
                              # PDE residual is evaluated
    "x_bc":  (N_bc,  d_in),   # points on the spatial boundary
    "u_bc":  (N_bc,  d_out),  # value the solution must take at x_bc
                              # (boundary condition, e.g. 0 for Poisson)
    "x_ic":  (N_ic,  d_in),   # points at the initial time t = t0
    "u_ic":  (N_ic,  d_out),  # value the solution must take at x_ic
                              # (initial condition)
}

# ---- supervised loss -----------------------------------------------------
batch = {
    "x": (N, d_in),           # points where the network is compared with the
                              # reference solution (taken from its grid)
    "u": (N, d_out),          # reference solution at x (the targets)
}
```
the same keys are kept for every pinn problem.
- All arrays are FP32, and the first axis is always "which point".
- A problem without a term passes an empty array, for example x_ic with shape (0, d_in) for Poisson, which has no initial condition. The keys never disappear, so the exported function always has the same inputs.
- Points are inputs, not constants. Everything that changes per step lives in batch. Fixed data such as the causal matrix is the still-open "inputs or constants" question in the spec.

### `meta.json`
The exporter simply flattens all arrays into a long function signature for the C headers. E.g
``` c
poisson_pinn_train(in0, in1, in2, ..., out0, out1, ...)
```
Nothing in there says which are weights, biases, inputs, etc. We need a file which describes the training step function so that it is easier to debug incorrect results. `meta.json` is that file. We need to specify the format of this file. E.g:
``` json
{
  "problem": "poisson", "loss": "pinn", "size": "w50-d3-n16",
  "seed": 0, "jax": "0.x.y", "commit": "a1b2c3d",
  "inputs":  [{"name": "params.0.w", "shape": [50, 1], "dtype": "f32"},
              {"name": "params.0.b", "shape": [50],    "dtype": "f32"},
              {"name": "batch.x_res", "shape": [16, 1], "dtype": "f32"}],
  "outputs": [{"name": "params.0.w", "shape": [50, 1], "dtype": "f32"}]
}
```

### Results format
- Metric names and units: `cycles`, `dot_general_count`, `macs`, `time_per_step_ms`...
- Exports go in exports/<problem>/<loss>/<size>/
- `<size>` string format needs to be determined too.

| Column   | Example           |
|:---------|:------------------|
| problem  | burgers           |
| loss     | pinn              |
| size     | ...               |
| target   | magia             |
| platform | 4x4-nospatz-gvsoc |
| metric   | cycles            |
| value    | 89551             |
| unit     | cycles            |
| seed     | 0                 |
| commit   | a1c2b3            |


