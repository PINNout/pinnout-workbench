from testgen import write_data, export_mlir

import jax
import numpy as np
import jax.numpy as jnp
from jax import jit, random

from pathlib import Path

here = Path(__file__).resolve().parent
out = here / "tanh_mlir" / "include" / "tanh_mlir_data.h"

@jit
def tanh(x1):
    return jnp.tanh(x1)

if __name__ == "__main__":
    x1 = np.float32(np.concatenate([np.linspace(-10, 10, 400), np.linspace(-0.001, 0.001, 30), np.linspace(7.9, 8.1, 100), np.linspace(-8.1, -7.9, 100), np.linspace(-100, 100, 50)]))
    C = np.float32(np.tanh(np.float64(x1), dtype=np.float64))

    inputs = {"A": x1}

    write_data("tanh_mlir", inputs, {"C": C}, out)
    export_mlir(tanh, list(inputs.values()), here / "tanh_mlir_from_jax.mlir")
