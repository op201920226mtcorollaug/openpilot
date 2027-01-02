#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8990574607104002948);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2538837772411471979);
void pose_H_mod_fun(double *state, double *out_8462445713041496375);
void pose_f_fun(double *state, double dt, double *out_558382126324351870);
void pose_F_fun(double *state, double dt, double *out_4029050294393212241);
void pose_h_4(double *state, double *unused, double *out_8783227424541777081);
void pose_H_4(double *state, double *unused, double *out_6212491150824147669);
void pose_h_10(double *state, double *unused, double *out_7325827809336979243);
void pose_H_10(double *state, double *unused, double *out_2534632378198403998);
void pose_h_13(double *state, double *unused, double *out_6472802215251313907);
void pose_H_13(double *state, double *unused, double *out_3000217325491814868);
void pose_h_14(double *state, double *unused, double *out_4879435250582758673);
void pose_H_14(double *state, double *unused, double *out_9151464490590031651);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}