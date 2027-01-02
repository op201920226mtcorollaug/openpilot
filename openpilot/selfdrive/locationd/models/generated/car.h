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
void car_err_fun(double *nom_x, double *delta_x, double *out_7692419275571085949);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5896551179564151508);
void car_H_mod_fun(double *state, double *out_6514369926335163164);
void car_f_fun(double *state, double dt, double *out_2159618627453997558);
void car_F_fun(double *state, double dt, double *out_6071161943717708382);
void car_h_25(double *state, double *unused, double *out_6309144859439000438);
void car_H_25(double *state, double *unused, double *out_2739185921462151215);
void car_h_24(double *state, double *unused, double *out_2781992490709039835);
void car_H_24(double *state, double *unused, double *out_2007323405504357819);
void car_h_30(double *state, double *unused, double *out_4907180401288543470);
void car_H_30(double *state, double *unused, double *out_5257518879969399842);
void car_h_26(double *state, double *unused, double *out_9188744242532203978);
void car_H_26(double *state, double *unused, double *out_1002317397411905009);
void car_h_27(double *state, double *unused, double *out_101987071958379383);
void car_H_27(double *state, double *unused, double *out_3082755568168974931);
void car_h_29(double *state, double *unused, double *out_3498476418355683183);
void car_H_29(double *state, double *unused, double *out_5767750224283792026);
void car_h_28(double *state, double *unused, double *out_2710565031311474000);
void car_H_28(double *state, double *unused, double *out_685351207214261452);
void car_h_31(double *state, double *unused, double *out_994536810750015231);
void car_H_31(double *state, double *unused, double *out_1628525499645256485);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}