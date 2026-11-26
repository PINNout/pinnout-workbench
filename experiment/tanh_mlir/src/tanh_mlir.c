#define fabsf __builtin_fabsf
#include <stddef.h>
#include <math.h>
#include <stdbool.h>

void tanh_mlir(float v1[680], float v2[680]) {
  float v3 = 1.198258360e-06f;
  float v4 = 1.185347060e-04f;
  float v5 = 2.268434740e-03f;
  float v6 = 4.893525040e-03f;
  float v7 = -2.760768370e-16f;
  float v8 = 2.000187940e-13f;
  float v9 = -8.604671840e-11f;
  float v10 = 5.122297250e-08f;
  float v11 = 1.485722350e-05f;
  float v12 = 6.372619540e-04f;
  float v13 = 4.893524570e-03f;
  float v14 = 3.999999900e-04f;
  float v15 = 7.998811720e+00f;
  float v16 = -7.998811720e+00f;
  size_t v17 = 0;
  size_t v18 = 680;
  size_t v19 = 1;
  for (size_t i20 = v17; i20 < v18; i20 += v19) {
    float v21 = v1[i20];
    bool v22 = v21 < v15;
    bool v23 = v21 != v21;
    bool v24 = v15 != v15;
    bool v25 = v23 || v24;
    bool v26 = v25 || v22;
    float v27 = v26 ? v21 : v15;
    bool v28 = v27 > v16;
    bool v29 = v27 != v27;
    bool v30 = v16 != v16;
    bool v31 = v29 || v30;
    bool v32 = v31 || v28;
    float v33 = v32 ? v27 : v16;
    float v34 = fabsf(v21);
    bool v35 = v34 < v14;
    bool v36 = v34 == v34;
    bool v37 = v14 == v14;
    bool v38 = v36 && v37;
    bool v39 = v38 && v35;
    float v40 = v33 * v33;
    float v41 = v40 * v7;
    float v42 = v41 + v8;
    float v43 = v40 * v42;
    float v44 = v43 + v9;
    float v45 = v40 * v44;
    float v46 = v45 + v10;
    float v47 = v40 * v46;
    float v48 = v47 + v11;
    float v49 = v40 * v48;
    float v50 = v49 + v12;
    float v51 = v40 * v50;
    float v52 = v51 + v13;
    float v53 = v33 * v52;
    float v54 = v40 * v3;
    float v55 = v54 + v4;
    float v56 = v40 * v55;
    float v57 = v56 + v5;
    float v58 = v40 * v57;
    float v59 = v58 + v6;
    float v60 = v53 / v59;
    float v61 = v39 ? v33 : v60;
    v2[i20] = v61;
  }
  return;
}

