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
void car_err_fun(double *nom_x, double *delta_x, double *out_1507524955255476727);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8873186351339600944);
void car_H_mod_fun(double *state, double *out_6721901159724794812);
void car_f_fun(double *state, double dt, double *out_3972646610229043209);
void car_F_fun(double *state, double dt, double *out_8171845332751181819);
void car_h_25(double *state, double *unused, double *out_3847335914892635061);
void car_H_25(double *state, double *unused, double *out_3912365863267692730);
void car_h_24(double *state, double *unused, double *out_5594005703456492577);
void car_H_24(double *state, double *unused, double *out_2214854638893989467);
void car_h_30(double *state, double *unused, double *out_4033936735861414124);
void car_H_30(double *state, double *unused, double *out_6430698821774941357);
void car_h_26(double *state, double *unused, double *out_9070940101962106929);
void car_H_26(double *state, double *unused, double *out_7216891833028493331);
void car_h_27(double *state, double *unused, double *out_1154337352768210584);
void car_H_27(double *state, double *unused, double *out_8654292892958884574);
void car_h_29(double *state, double *unused, double *out_6608927904052461857);
void car_H_29(double *state, double *unused, double *out_6940930166089333541);
void car_h_28(double *state, double *unused, double *out_6156010620429056229);
void car_H_28(double *state, double *unused, double *out_1858531149019802967);
void car_h_31(double *state, double *unused, double *out_7484785443146657411);
void car_H_31(double *state, double *unused, double *out_6590683730795141855);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}