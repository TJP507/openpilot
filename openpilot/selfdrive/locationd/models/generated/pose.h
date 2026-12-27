#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3049256891710112756);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2540070714751537208);
void pose_H_mod_fun(double *state, double *out_9052615993279894196);
void pose_f_fun(double *state, double dt, double *out_5977542051548346994);
void pose_F_fun(double *state, double dt, double *out_288140189684916350);
void pose_h_4(double *state, double *unused, double *out_6947647335334185937);
void pose_H_4(double *state, double *unused, double *out_4437988956350577832);
void pose_h_10(double *state, double *unused, double *out_7304096122222776646);
void pose_H_10(double *state, double *unused, double *out_8972430114254193983);
void pose_h_13(double *state, double *unused, double *out_4815571951708478959);
void pose_H_13(double *state, double *unused, double *out_3172642251966123097);
void pose_h_14(double *state, double *unused, double *out_5967676110710920117);
void pose_H_14(double *state, double *unused, double *out_474748100011093303);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}