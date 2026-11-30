#!/usr/bin/env bash
set -eo pipefail
cd "$(git rev-parse --show-toplevel)"

file_name=${1:?usage: $(basename "$0") <file_name>}

stablehlo-opt "${file_name}" \
	      --stablehlo-legalize-to-linalg="enable-primitive-ops" \
	      --linalg-specialize-generic-ops \
    | pinc-opt --mlir-print-ir-after-failure \
	       --one-shot-bufferize="bufferize-function-boundaries buffer-alignment=0 function-boundary-type-conversion=identity-layout-map" \
	       --buffer-results-to-out-params="modify-public-functions hoist-static-allocs" \
	       --convert-linalg-to-loops \
	       --fold-memref-alias-ops \
	       --affine-expand-index-ops \
	       --lower-affine \
	       --canonicalize \
	       --pinc-math-approx \
	       --math-expand-ops="ops=fma,ceil" \
	       --convert-math-to-emitc="language-target=c99" \
	       --convert-to-emitc \
    | mlir-translate --mlir-to-cpp
