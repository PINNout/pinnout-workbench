#define fabsf __builtin_fabsf
#include <stddef.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

void sin_mlir(float v1[680], float v2[680]) {
  int32_t v3 = 1;
  int32_t v4 = 3;
  float v5 = -2.596301840e-07f;
  float v6 = 2.475623480e-05f;
  float v7 = -1.388833040e-03f;
  float v8 = 4.166664180e-02f;
  float v9 = -5.000000000e-01f;
  float v10 = -2.502932790e-08f;
  float v11 = 2.760012650e-06f;
  float v12 = -1.984260450e-04f;
  float v13 = 8.333347740e-03f;
  float v14 = -1.666666720e-01f;
  float v15 = -1.000000000e+00f;
  float v16 = 1.000000000e+00f;
  float v17 = 1.570796370e+00f;
  float v18 = 6.366197460e-01f;
  size_t v19 = 0;
  size_t v20 = 680;
  size_t v21 = 1;
  for (size_t i22 = v19; i22 < v20; i22 += v21) {
    float v23 = v1[i22];
    float v24 = v23 * v18;
    int32_t v25 = (int32_t) v24;
    float v26 = (float) v25;
    float v27 = v26 - v16;
    bool v28 = v26 > v24;
    bool v29 = v26 == v26;
    bool v30 = v24 == v24;
    bool v31 = v29 && v30;
    bool v32 = v31 && v28;
    float v33 = v32 ? v27 : v26;
    float v34 = v33 * v17;
    float v35 = v23 - v34;
    int32_t v36 = (int32_t) v33;
    uint32_t v37 = (uint32_t) v36;
    uint32_t v38 = (uint32_t) v4;
    uint32_t v39 = v37 & v38;
    int32_t v40 = (int32_t) v39;
    bool v41 = v40 == v3;
    bool v42 = v40 == v4;
    bool v43 = v41 | v42;
    bool v44 = v40 > v3;
    float v45 = v35 * v35;
    float v46 = v43 ? v16 : v35;
    float v47 = v43 ? v9 : v14;
    float v48 = v43 ? v8 : v13;
    float v49 = v43 ? v7 : v12;
    float v50 = v43 ? v6 : v11;
    float v51 = v43 ? v5 : v10;
    float v52 = v45 * v51;
    float v53 = v52 + v50;
    float v54 = v45 * v53;
    float v55 = v54 + v49;
    float v56 = v45 * v55;
    float v57 = v56 + v48;
    float v58 = v45 * v57;
    float v59 = v58 + v47;
    float v60 = v45 * v59;
    float v61 = v60 + v16;
    float v62 = v46 * v61;
    float v63 = v62 * v15;
    float v64 = v44 ? v63 : v62;
    v2[i22] = v64;
  }
  return;
}

