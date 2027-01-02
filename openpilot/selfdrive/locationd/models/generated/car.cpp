#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4278957816080403899) {
   out_4278957816080403899[0] = delta_x[0] + nom_x[0];
   out_4278957816080403899[1] = delta_x[1] + nom_x[1];
   out_4278957816080403899[2] = delta_x[2] + nom_x[2];
   out_4278957816080403899[3] = delta_x[3] + nom_x[3];
   out_4278957816080403899[4] = delta_x[4] + nom_x[4];
   out_4278957816080403899[5] = delta_x[5] + nom_x[5];
   out_4278957816080403899[6] = delta_x[6] + nom_x[6];
   out_4278957816080403899[7] = delta_x[7] + nom_x[7];
   out_4278957816080403899[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9156909913269132027) {
   out_9156909913269132027[0] = -nom_x[0] + true_x[0];
   out_9156909913269132027[1] = -nom_x[1] + true_x[1];
   out_9156909913269132027[2] = -nom_x[2] + true_x[2];
   out_9156909913269132027[3] = -nom_x[3] + true_x[3];
   out_9156909913269132027[4] = -nom_x[4] + true_x[4];
   out_9156909913269132027[5] = -nom_x[5] + true_x[5];
   out_9156909913269132027[6] = -nom_x[6] + true_x[6];
   out_9156909913269132027[7] = -nom_x[7] + true_x[7];
   out_9156909913269132027[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7780973949294894678) {
   out_7780973949294894678[0] = 1.0;
   out_7780973949294894678[1] = 0.0;
   out_7780973949294894678[2] = 0.0;
   out_7780973949294894678[3] = 0.0;
   out_7780973949294894678[4] = 0.0;
   out_7780973949294894678[5] = 0.0;
   out_7780973949294894678[6] = 0.0;
   out_7780973949294894678[7] = 0.0;
   out_7780973949294894678[8] = 0.0;
   out_7780973949294894678[9] = 0.0;
   out_7780973949294894678[10] = 1.0;
   out_7780973949294894678[11] = 0.0;
   out_7780973949294894678[12] = 0.0;
   out_7780973949294894678[13] = 0.0;
   out_7780973949294894678[14] = 0.0;
   out_7780973949294894678[15] = 0.0;
   out_7780973949294894678[16] = 0.0;
   out_7780973949294894678[17] = 0.0;
   out_7780973949294894678[18] = 0.0;
   out_7780973949294894678[19] = 0.0;
   out_7780973949294894678[20] = 1.0;
   out_7780973949294894678[21] = 0.0;
   out_7780973949294894678[22] = 0.0;
   out_7780973949294894678[23] = 0.0;
   out_7780973949294894678[24] = 0.0;
   out_7780973949294894678[25] = 0.0;
   out_7780973949294894678[26] = 0.0;
   out_7780973949294894678[27] = 0.0;
   out_7780973949294894678[28] = 0.0;
   out_7780973949294894678[29] = 0.0;
   out_7780973949294894678[30] = 1.0;
   out_7780973949294894678[31] = 0.0;
   out_7780973949294894678[32] = 0.0;
   out_7780973949294894678[33] = 0.0;
   out_7780973949294894678[34] = 0.0;
   out_7780973949294894678[35] = 0.0;
   out_7780973949294894678[36] = 0.0;
   out_7780973949294894678[37] = 0.0;
   out_7780973949294894678[38] = 0.0;
   out_7780973949294894678[39] = 0.0;
   out_7780973949294894678[40] = 1.0;
   out_7780973949294894678[41] = 0.0;
   out_7780973949294894678[42] = 0.0;
   out_7780973949294894678[43] = 0.0;
   out_7780973949294894678[44] = 0.0;
   out_7780973949294894678[45] = 0.0;
   out_7780973949294894678[46] = 0.0;
   out_7780973949294894678[47] = 0.0;
   out_7780973949294894678[48] = 0.0;
   out_7780973949294894678[49] = 0.0;
   out_7780973949294894678[50] = 1.0;
   out_7780973949294894678[51] = 0.0;
   out_7780973949294894678[52] = 0.0;
   out_7780973949294894678[53] = 0.0;
   out_7780973949294894678[54] = 0.0;
   out_7780973949294894678[55] = 0.0;
   out_7780973949294894678[56] = 0.0;
   out_7780973949294894678[57] = 0.0;
   out_7780973949294894678[58] = 0.0;
   out_7780973949294894678[59] = 0.0;
   out_7780973949294894678[60] = 1.0;
   out_7780973949294894678[61] = 0.0;
   out_7780973949294894678[62] = 0.0;
   out_7780973949294894678[63] = 0.0;
   out_7780973949294894678[64] = 0.0;
   out_7780973949294894678[65] = 0.0;
   out_7780973949294894678[66] = 0.0;
   out_7780973949294894678[67] = 0.0;
   out_7780973949294894678[68] = 0.0;
   out_7780973949294894678[69] = 0.0;
   out_7780973949294894678[70] = 1.0;
   out_7780973949294894678[71] = 0.0;
   out_7780973949294894678[72] = 0.0;
   out_7780973949294894678[73] = 0.0;
   out_7780973949294894678[74] = 0.0;
   out_7780973949294894678[75] = 0.0;
   out_7780973949294894678[76] = 0.0;
   out_7780973949294894678[77] = 0.0;
   out_7780973949294894678[78] = 0.0;
   out_7780973949294894678[79] = 0.0;
   out_7780973949294894678[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5584732215557829320) {
   out_5584732215557829320[0] = state[0];
   out_5584732215557829320[1] = state[1];
   out_5584732215557829320[2] = state[2];
   out_5584732215557829320[3] = state[3];
   out_5584732215557829320[4] = state[4];
   out_5584732215557829320[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5584732215557829320[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5584732215557829320[7] = state[7];
   out_5584732215557829320[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5604435347859714797) {
   out_5604435347859714797[0] = 1;
   out_5604435347859714797[1] = 0;
   out_5604435347859714797[2] = 0;
   out_5604435347859714797[3] = 0;
   out_5604435347859714797[4] = 0;
   out_5604435347859714797[5] = 0;
   out_5604435347859714797[6] = 0;
   out_5604435347859714797[7] = 0;
   out_5604435347859714797[8] = 0;
   out_5604435347859714797[9] = 0;
   out_5604435347859714797[10] = 1;
   out_5604435347859714797[11] = 0;
   out_5604435347859714797[12] = 0;
   out_5604435347859714797[13] = 0;
   out_5604435347859714797[14] = 0;
   out_5604435347859714797[15] = 0;
   out_5604435347859714797[16] = 0;
   out_5604435347859714797[17] = 0;
   out_5604435347859714797[18] = 0;
   out_5604435347859714797[19] = 0;
   out_5604435347859714797[20] = 1;
   out_5604435347859714797[21] = 0;
   out_5604435347859714797[22] = 0;
   out_5604435347859714797[23] = 0;
   out_5604435347859714797[24] = 0;
   out_5604435347859714797[25] = 0;
   out_5604435347859714797[26] = 0;
   out_5604435347859714797[27] = 0;
   out_5604435347859714797[28] = 0;
   out_5604435347859714797[29] = 0;
   out_5604435347859714797[30] = 1;
   out_5604435347859714797[31] = 0;
   out_5604435347859714797[32] = 0;
   out_5604435347859714797[33] = 0;
   out_5604435347859714797[34] = 0;
   out_5604435347859714797[35] = 0;
   out_5604435347859714797[36] = 0;
   out_5604435347859714797[37] = 0;
   out_5604435347859714797[38] = 0;
   out_5604435347859714797[39] = 0;
   out_5604435347859714797[40] = 1;
   out_5604435347859714797[41] = 0;
   out_5604435347859714797[42] = 0;
   out_5604435347859714797[43] = 0;
   out_5604435347859714797[44] = 0;
   out_5604435347859714797[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5604435347859714797[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5604435347859714797[47] = -dt*stiffness_front*state[0]/state[1];
   out_5604435347859714797[48] = -dt*stiffness_front*state[0]/state[1];
   out_5604435347859714797[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5604435347859714797[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5604435347859714797[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5604435347859714797[52] = dt*stiffness_front*state[0]/state[1];
   out_5604435347859714797[53] = -9.8100000000000005*dt;
   out_5604435347859714797[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5604435347859714797[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5604435347859714797[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5604435347859714797[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5604435347859714797[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5604435347859714797[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5604435347859714797[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5604435347859714797[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5604435347859714797[62] = 0;
   out_5604435347859714797[63] = 0;
   out_5604435347859714797[64] = 0;
   out_5604435347859714797[65] = 0;
   out_5604435347859714797[66] = 0;
   out_5604435347859714797[67] = 0;
   out_5604435347859714797[68] = 0;
   out_5604435347859714797[69] = 0;
   out_5604435347859714797[70] = 1;
   out_5604435347859714797[71] = 0;
   out_5604435347859714797[72] = 0;
   out_5604435347859714797[73] = 0;
   out_5604435347859714797[74] = 0;
   out_5604435347859714797[75] = 0;
   out_5604435347859714797[76] = 0;
   out_5604435347859714797[77] = 0;
   out_5604435347859714797[78] = 0;
   out_5604435347859714797[79] = 0;
   out_5604435347859714797[80] = 1;
}
void h_25(double *state, double *unused, double *out_7449655826350783104) {
   out_7449655826350783104[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1412214276617342559) {
   out_1412214276617342559[0] = 0;
   out_1412214276617342559[1] = 0;
   out_1412214276617342559[2] = 0;
   out_1412214276617342559[3] = 0;
   out_1412214276617342559[4] = 0;
   out_1412214276617342559[5] = 0;
   out_1412214276617342559[6] = 1;
   out_1412214276617342559[7] = 0;
   out_1412214276617342559[8] = 0;
}
void h_24(double *state, double *unused, double *out_7165423737343318704) {
   out_7165423737343318704[0] = state[4];
   out_7165423737343318704[1] = state[5];
}
void H_24(double *state, double *unused, double *out_813493507361526003) {
   out_813493507361526003[0] = 0;
   out_813493507361526003[1] = 0;
   out_813493507361526003[2] = 0;
   out_813493507361526003[3] = 0;
   out_813493507361526003[4] = 1;
   out_813493507361526003[5] = 0;
   out_813493507361526003[6] = 0;
   out_813493507361526003[7] = 0;
   out_813493507361526003[8] = 0;
   out_813493507361526003[9] = 0;
   out_813493507361526003[10] = 0;
   out_813493507361526003[11] = 0;
   out_813493507361526003[12] = 0;
   out_813493507361526003[13] = 0;
   out_813493507361526003[14] = 1;
   out_813493507361526003[15] = 0;
   out_813493507361526003[16] = 0;
   out_813493507361526003[17] = 0;
}
void h_30(double *state, double *unused, double *out_363988091909178643) {
   out_363988091909178643[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5504476064874274196) {
   out_5504476064874274196[0] = 0;
   out_5504476064874274196[1] = 0;
   out_5504476064874274196[2] = 0;
   out_5504476064874274196[3] = 0;
   out_5504476064874274196[4] = 1;
   out_5504476064874274196[5] = 0;
   out_5504476064874274196[6] = 0;
   out_5504476064874274196[7] = 0;
   out_5504476064874274196[8] = 0;
}
void h_26(double *state, double *unused, double *out_6638774611883887136) {
   out_6638774611883887136[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5153717595491398783) {
   out_5153717595491398783[0] = 0;
   out_5153717595491398783[1] = 0;
   out_5153717595491398783[2] = 0;
   out_5153717595491398783[3] = 0;
   out_5153717595491398783[4] = 0;
   out_5153717595491398783[5] = 0;
   out_5153717595491398783[6] = 0;
   out_5153717595491398783[7] = 1;
   out_5153717595491398783[8] = 0;
}
void h_27(double *state, double *unused, double *out_6622105993499826285) {
   out_6622105993499826285[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3329712753073849285) {
   out_3329712753073849285[0] = 0;
   out_3329712753073849285[1] = 0;
   out_3329712753073849285[2] = 0;
   out_3329712753073849285[3] = 1;
   out_3329712753073849285[4] = 0;
   out_3329712753073849285[5] = 0;
   out_3329712753073849285[6] = 0;
   out_3329712753073849285[7] = 0;
   out_3329712753073849285[8] = 0;
}
void h_29(double *state, double *unused, double *out_2984656465245803935) {
   out_2984656465245803935[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6014707409188666380) {
   out_6014707409188666380[0] = 0;
   out_6014707409188666380[1] = 1;
   out_6014707409188666380[2] = 0;
   out_6014707409188666380[3] = 0;
   out_6014707409188666380[4] = 0;
   out_6014707409188666380[5] = 0;
   out_6014707409188666380[6] = 0;
   out_6014707409188666380[7] = 0;
   out_6014707409188666380[8] = 0;
}
void h_28(double *state, double *unused, double *out_7292009986610658724) {
   out_7292009986610658724[0] = state[0];
}
void H_28(double *state, double *unused, double *out_932308392119135806) {
   out_932308392119135806[0] = 1;
   out_932308392119135806[1] = 0;
   out_932308392119135806[2] = 0;
   out_932308392119135806[3] = 0;
   out_932308392119135806[4] = 0;
   out_932308392119135806[5] = 0;
   out_932308392119135806[6] = 0;
   out_932308392119135806[7] = 0;
   out_932308392119135806[8] = 0;
}
void h_31(double *state, double *unused, double *out_7359638719104746162) {
   out_7359638719104746162[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1381568314740382131) {
   out_1381568314740382131[0] = 0;
   out_1381568314740382131[1] = 0;
   out_1381568314740382131[2] = 0;
   out_1381568314740382131[3] = 0;
   out_1381568314740382131[4] = 0;
   out_1381568314740382131[5] = 0;
   out_1381568314740382131[6] = 0;
   out_1381568314740382131[7] = 0;
   out_1381568314740382131[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_4278957816080403899) {
  err_fun(nom_x, delta_x, out_4278957816080403899);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9156909913269132027) {
  inv_err_fun(nom_x, true_x, out_9156909913269132027);
}
void car_H_mod_fun(double *state, double *out_7780973949294894678) {
  H_mod_fun(state, out_7780973949294894678);
}
void car_f_fun(double *state, double dt, double *out_5584732215557829320) {
  f_fun(state,  dt, out_5584732215557829320);
}
void car_F_fun(double *state, double dt, double *out_5604435347859714797) {
  F_fun(state,  dt, out_5604435347859714797);
}
void car_h_25(double *state, double *unused, double *out_7449655826350783104) {
  h_25(state, unused, out_7449655826350783104);
}
void car_H_25(double *state, double *unused, double *out_1412214276617342559) {
  H_25(state, unused, out_1412214276617342559);
}
void car_h_24(double *state, double *unused, double *out_7165423737343318704) {
  h_24(state, unused, out_7165423737343318704);
}
void car_H_24(double *state, double *unused, double *out_813493507361526003) {
  H_24(state, unused, out_813493507361526003);
}
void car_h_30(double *state, double *unused, double *out_363988091909178643) {
  h_30(state, unused, out_363988091909178643);
}
void car_H_30(double *state, double *unused, double *out_5504476064874274196) {
  H_30(state, unused, out_5504476064874274196);
}
void car_h_26(double *state, double *unused, double *out_6638774611883887136) {
  h_26(state, unused, out_6638774611883887136);
}
void car_H_26(double *state, double *unused, double *out_5153717595491398783) {
  H_26(state, unused, out_5153717595491398783);
}
void car_h_27(double *state, double *unused, double *out_6622105993499826285) {
  h_27(state, unused, out_6622105993499826285);
}
void car_H_27(double *state, double *unused, double *out_3329712753073849285) {
  H_27(state, unused, out_3329712753073849285);
}
void car_h_29(double *state, double *unused, double *out_2984656465245803935) {
  h_29(state, unused, out_2984656465245803935);
}
void car_H_29(double *state, double *unused, double *out_6014707409188666380) {
  H_29(state, unused, out_6014707409188666380);
}
void car_h_28(double *state, double *unused, double *out_7292009986610658724) {
  h_28(state, unused, out_7292009986610658724);
}
void car_H_28(double *state, double *unused, double *out_932308392119135806) {
  H_28(state, unused, out_932308392119135806);
}
void car_h_31(double *state, double *unused, double *out_7359638719104746162) {
  h_31(state, unused, out_7359638719104746162);
}
void car_H_31(double *state, double *unused, double *out_1381568314740382131) {
  H_31(state, unused, out_1381568314740382131);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
