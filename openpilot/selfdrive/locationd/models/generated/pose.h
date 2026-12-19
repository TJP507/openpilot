#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3726160678878386243);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2155180200312793477);
void pose_H_mod_fun(double *state, double *out_1509487654575086814);
void pose_f_fun(double *state, double dt, double *out_7482202342695949568);
void pose_F_fun(double *state, double dt, double *out_2369821553326384413);
void pose_h_4(double *state, double *unused, double *out_6427218701964071028);
void pose_H_4(double *state, double *unused, double *out_4338594152176871907);
void pose_h_10(double *state, double *unused, double *out_3349948941358678945);
void pose_H_10(double *state, double *unused, double *out_5167369594330792195);
void pose_h_13(double *state, double *unused, double *out_9185091451685157654);
void pose_H_13(double *state, double *unused, double *out_1126320326844539106);
void pose_h_14(double *state, double *unused, double *out_6619584203704594921);
void pose_H_14(double *state, double *unused, double *out_375353295837387378);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}