#include <stddef.h>
#include <stdint.h>
#include "tile.h"
#include "idma.h"
#include "redmule.h"
#include "eventunit.h"
void matmul_redmule(_Float16 v1[16][16], _Float16 v2[16][16], _Float16 v3[16][16]) {
  int32_t v4 = 1024;
  int32_t v5 = 1;
  int32_t v6 = 0;
  int32_t v7 = 512;
  int32_t v8 = 16;
  _Float16 v9 = 0.0e+00f16;
  size_t v10 = 0;
  size_t v11 = 16;
  size_t v12 = 1;
  for (size_t i13 = v10; i13 < v11; i13 += v12) {
    for (size_t j14 = v10; j14 < v11; j14 += v12) {
      v3[i13][j14] = v9;
    }
  }
  int32_t v15 = get_hartid();
  int32_t v16 = get_l1_base(v15);
  uint32_t v17 = (uint32_t) v16;
  uint32_t v18 = (uint32_t) v7;
  uint32_t v19 = v17 + v18;
  int32_t v20 = (int32_t) v19;
  uint32_t v21 = (uint32_t) v16;
  uint32_t v22 = (uint32_t) v4;
  uint32_t v23 = v21 + v22;
  int32_t v24 = (int32_t) v23;
  size_t v25 = 0;
  _Float16* v26 = &v1[v25][v25];
  size_t v27 = (size_t) v26;
  size_t v28 = 0;
  _Float16* v29 = &v2[v28][v28];
  size_t v30 = (size_t) v29;
  size_t v31 = 0;
  _Float16* v32 = &v3[v31][v31];
  size_t v33 = (size_t) v32;
  ptrdiff_t v34 = (ptrdiff_t) v27;
  int32_t v35 = (int32_t) v34;
  ptrdiff_t v36 = (ptrdiff_t) v30;
  int32_t v37 = (int32_t) v36;
  ptrdiff_t v38 = (ptrdiff_t) v33;
  int32_t v39 = (int32_t) v38;
  idma_memcpy_1d(v6, v35, v16, v7);
  eu_idma_wait_a2o(WFE);
  idma_memcpy_1d(v6, v37, v20, v7);
  eu_idma_wait_a2o(WFE);
  idma_memcpy_1d(v6, v39, v24, v7);
  eu_idma_wait_a2o(WFE);
  redmule_gemm(v16, v20, v24, v8, v8, v8);
  eu_redmule_wait(WFE);
  idma_memcpy_1d(v5, v39, v24, v7);
  eu_idma_wait_o2a(WFE);
  return;
}

