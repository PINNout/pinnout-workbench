#!/usr/bin/env bash
set -eo pipefail
cd "$(git rev-parse --show-toplevel)"
path="experiment/matmul_redmule"

mkdir -p "$path/src"
mkdir -p "$path/include"

{
    stablehlo-opt "experiment/matmul_redmule_from_jax.mlir" \
		  --stablehlo-legalize-to-linalg="enable-primitive-ops" \
		  --linalg-specialize-generic-ops \
	| pinc-opt --mlir-print-ir-after-failure \
		   --one-shot-bufferize="bufferize-function-boundaries buffer-alignment=0 function-boundary-type-conversion=identity-layout-map" \
		   --buffer-results-to-out-params="modify-public-functions hoist-static-allocs" \
		   --pinc-redmule \
		   --convert-linalg-to-loops \
		   --fold-memref-alias-ops \
		   --affine-expand-index-ops \
		   --lower-affine \
		   --canonicalize \
		   --convert-math-to-emitc="language-target=c99" \
		   --convert-to-emitc \
		   --pinc-memref-to-emitc \
		   --reconcile-unrealized-casts \
	| mlir-translate --mlir-to-cpp
} > "$path/src/matmul_redmule.c"

sed -i "s/void main(/void matmul_redmule(/" "$path/src/matmul_redmule.c"

# Declaration header for the generated function: its first line, with " {" -> ";"
{
    printf '#pragma once\n#include <stddef.h>\n\n'
    grep -m1 "^void matmul_redmule(" "$path/src/matmul_redmule.c" | sed 's/ {$/;/'
} > "$path/include/matmul_redmule.h"


sed "s/@NAME@/matmul_redmule/g" "experiment/templates/CMakeLists.txt.in" > "$path/CMakeLists.txt"

#sed "s/@NAME@/matmul_redmule/g" "experiment/templates/test.c.in" > "$path/src/test.c"

grep -qx "add_subdirectory(matmul_redmule)" experiment/CMakeLists.txt \
  || echo "add_subdirectory(matmul_redmule)" >> experiment/CMakeLists.txt
