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
void car_err_fun(double *nom_x, double *delta_x, double *out_504092476912643453);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7817485472295802250);
void car_H_mod_fun(double *state, double *out_909448757707684004);
void car_f_fun(double *state, double dt, double *out_793947911837352802);
void car_F_fun(double *state, double dt, double *out_6282138212310228276);
void car_h_25(double *state, double *unused, double *out_6740819406470709817);
void car_H_25(double *state, double *unused, double *out_1675896519789891253);
void car_h_24(double *state, double *unused, double *out_3073303390887426);
void car_H_24(double *state, double *unused, double *out_3597597763123121341);
void car_h_30(double *state, double *unused, double *out_6139401248857346263);
void car_H_30(double *state, double *unused, double *out_842436438717357374);
void car_h_26(double *state, double *unused, double *out_5311851416006389444);
void car_H_26(double *state, double *unused, double *out_5417399838663947477);
void car_h_27(double *state, double *unused, double *out_6704251399577996154);
void car_H_27(double *state, double *unused, double *out_3979998778733556234);
void car_h_29(double *state, double *unused, double *out_3066801871323973804);
void car_H_29(double *state, double *unused, double *out_5693361505603107267);
void car_h_28(double *state, double *unused, double *out_8394699234313677114);
void car_H_28(double *state, double *unused, double *out_3729731234037781016);
void car_h_31(double *state, double *unused, double *out_8191450799099592984);
void car_H_31(double *state, double *unused, double *out_1645250557912930825);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}