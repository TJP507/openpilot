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
void car_err_fun(double *nom_x, double *delta_x, double *out_2075065900998445253);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7927489542451981065);
void car_H_mod_fun(double *state, double *out_6458351489359701255);
void car_f_fun(double *state, double dt, double *out_3438822462853009167);
void car_F_fun(double *state, double dt, double *out_2639522597858569052);
void car_h_25(double *state, double *unused, double *out_7336713836166449085);
void car_H_25(double *state, double *unused, double *out_1554659664175036415);
void car_h_24(double *state, double *unused, double *out_2017559469370932745);
void car_H_24(double *state, double *unused, double *out_622554759432113558);
void car_h_30(double *state, double *unused, double *out_6735295678553085531);
void car_H_30(double *state, double *unused, double *out_963673294332212212);
void car_h_26(double *state, double *unused, double *out_1509388462717760584);
void car_H_26(double *state, double *unused, double *out_5296162983049092639);
void car_h_27(double *state, double *unused, double *out_6108356969882256886);
void car_H_27(double *state, double *unused, double *out_1211090017468212699);
void car_h_29(double *state, double *unused, double *out_2470907441628234536);
void car_H_29(double *state, double *unused, double *out_1473904638646604396);
void car_h_28(double *state, double *unused, double *out_1486170940426148572);
void car_H_28(double *state, double *unused, double *out_3608494378422926178);
void car_h_31(double *state, double *unused, double *out_3346764980722430090);
void car_H_31(double *state, double *unused, double *out_5922371085282444115);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}