#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7224502849297867492);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4530678406635931139);
void pose_H_mod_fun(double *state, double *out_6504306880758012862);
void pose_f_fun(double *state, double dt, double *out_2590977796569942996);
void pose_F_fun(double *state, double dt, double *out_6122932122803042369);
void pose_h_4(double *state, double *unused, double *out_8457379684745875646);
void pose_H_4(double *state, double *unused, double *out_1400281856090650716);
void pose_h_10(double *state, double *unused, double *out_7322601410928521149);
void pose_H_10(double *state, double *unused, double *out_4872514062841636800);
void pose_h_13(double *state, double *unused, double *out_8979662613567168458);
void pose_H_13(double *state, double *unused, double *out_6210349352226050213);
void pose_h_14(double *state, double *unused, double *out_5085994942928728035);
void pose_H_14(double *state, double *unused, double *out_4483070288386023012);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}