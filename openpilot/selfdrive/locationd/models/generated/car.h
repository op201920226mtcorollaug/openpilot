#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4278957816080403899);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9156909913269132027);
void car_H_mod_fun(double *state, double *out_7780973949294894678);
void car_f_fun(double *state, double dt, double *out_5584732215557829320);
void car_F_fun(double *state, double dt, double *out_5604435347859714797);
void car_h_25(double *state, double *unused, double *out_7449655826350783104);
void car_H_25(double *state, double *unused, double *out_1412214276617342559);
void car_h_24(double *state, double *unused, double *out_7165423737343318704);
void car_H_24(double *state, double *unused, double *out_813493507361526003);
void car_h_30(double *state, double *unused, double *out_363988091909178643);
void car_H_30(double *state, double *unused, double *out_5504476064874274196);
void car_h_26(double *state, double *unused, double *out_6638774611883887136);
void car_H_26(double *state, double *unused, double *out_5153717595491398783);
void car_h_27(double *state, double *unused, double *out_6622105993499826285);
void car_H_27(double *state, double *unused, double *out_3329712753073849285);
void car_h_29(double *state, double *unused, double *out_2984656465245803935);
void car_H_29(double *state, double *unused, double *out_6014707409188666380);
void car_h_28(double *state, double *unused, double *out_7292009986610658724);
void car_H_28(double *state, double *unused, double *out_932308392119135806);
void car_h_31(double *state, double *unused, double *out_7359638719104746162);
void car_H_31(double *state, double *unused, double *out_1381568314740382131);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}