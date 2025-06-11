#define S1(zT2,zT3,i,j)	tmp[i][j] = SCALAR_VAL(0.0);
#define S2(zT3,zT4,zT5,i,j,k)	tmp[i][j] += alpha * A[i][k] * B[k][j];
#define S3(zT2,zT3,i,j)	D[i][j] *= beta;
#define S4(zT3,zT4,zT5,i,j,k)	D[i][j] += tmp[i][k] * C[k][j];

		int t1, t2, t3, t4, t5, t6, t7, t8, t9;

	register int lbv, ubv;

/* Start of CLooG code */
if (_PB_NI >= 1) {
  for (t2=0;t2<=_PB_NI-1;t2++) {
    if ((_PB_NJ >= 0) && (_PB_NL >= 0)) {
      for (t3=0;t3<=_PB_NJ+_PB_NL-1;t3++) {
        if (t3 <= _PB_NL-1) {
          S3(t2,t3,t2,t3);
        }
        if (t3 <= _PB_NJ-1) {
          S1(t2,t3,t2,t3);
        }
      }
    }
    if (_PB_NL <= -1) {
      for (t3=0;t3<=_PB_NJ-1;t3++) {
        S1(t2,t3,t2,t3);
      }
    }
    if (_PB_NJ <= -1) {
      for (t3=0;t3<=_PB_NL-1;t3++) {
        S3(t2,t3,t2,t3);
      }
    }
  }
  if (_PB_NJ >= 1) {
    for (t2=0;t2<=_PB_NI-1;t2++) {
      for (t3=0;t3<=_PB_NJ-1;t3++) {
        if (_PB_NK >= 1) {
          for (t5=0;t5<=_PB_NK-1;t5++) {
            S2(t2,t3,t5,t2,t3,t5);
          }
        }
        if (_PB_NL >= 1) {
          for (t5=0;t5<=_PB_NL-1;t5++) {
            S4(t2,t3,t5,t2,t5,t3);
          }
        }
      }
    }
  }
}
/* End of CLooG code */
