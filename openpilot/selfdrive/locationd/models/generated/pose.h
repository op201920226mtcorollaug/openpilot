#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7434209664407959409);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1064775178516471219);
void pose_H_mod_fun(double *state, double *out_2510575915899031871);
void pose_f_fun(double *state, double dt, double *out_3880428141903806340);
void pose_F_fun(double *state, double dt, double *out_7293143442238321307);
void pose_h_4(double *state, double *unused, double *out_7531915516436828052);
void pose_H_4(double *state, double *unused, double *out_763646162891917382);
void pose_h_10(double *state, double *unused, double *out_7923339811179670465);
void pose_H_10(double *state, double *unused, double *out_1840601043302156614);
void pose_h_13(double *state, double *unused, double *out_6933364692038316482);
void pose_H_13(double *state, double *unused, double *out_2448627662440415419);
void pose_h_14(double *state, double *unused, double *out_5749909527628338647);
void pose_H_14(double *state, double *unused, double *out_3199594693447567147);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}