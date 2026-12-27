#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_2075065900998445253) {
   out_2075065900998445253[0] = delta_x[0] + nom_x[0];
   out_2075065900998445253[1] = delta_x[1] + nom_x[1];
   out_2075065900998445253[2] = delta_x[2] + nom_x[2];
   out_2075065900998445253[3] = delta_x[3] + nom_x[3];
   out_2075065900998445253[4] = delta_x[4] + nom_x[4];
   out_2075065900998445253[5] = delta_x[5] + nom_x[5];
   out_2075065900998445253[6] = delta_x[6] + nom_x[6];
   out_2075065900998445253[7] = delta_x[7] + nom_x[7];
   out_2075065900998445253[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7927489542451981065) {
   out_7927489542451981065[0] = -nom_x[0] + true_x[0];
   out_7927489542451981065[1] = -nom_x[1] + true_x[1];
   out_7927489542451981065[2] = -nom_x[2] + true_x[2];
   out_7927489542451981065[3] = -nom_x[3] + true_x[3];
   out_7927489542451981065[4] = -nom_x[4] + true_x[4];
   out_7927489542451981065[5] = -nom_x[5] + true_x[5];
   out_7927489542451981065[6] = -nom_x[6] + true_x[6];
   out_7927489542451981065[7] = -nom_x[7] + true_x[7];
   out_7927489542451981065[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6458351489359701255) {
   out_6458351489359701255[0] = 1.0;
   out_6458351489359701255[1] = 0.0;
   out_6458351489359701255[2] = 0.0;
   out_6458351489359701255[3] = 0.0;
   out_6458351489359701255[4] = 0.0;
   out_6458351489359701255[5] = 0.0;
   out_6458351489359701255[6] = 0.0;
   out_6458351489359701255[7] = 0.0;
   out_6458351489359701255[8] = 0.0;
   out_6458351489359701255[9] = 0.0;
   out_6458351489359701255[10] = 1.0;
   out_6458351489359701255[11] = 0.0;
   out_6458351489359701255[12] = 0.0;
   out_6458351489359701255[13] = 0.0;
   out_6458351489359701255[14] = 0.0;
   out_6458351489359701255[15] = 0.0;
   out_6458351489359701255[16] = 0.0;
   out_6458351489359701255[17] = 0.0;
   out_6458351489359701255[18] = 0.0;
   out_6458351489359701255[19] = 0.0;
   out_6458351489359701255[20] = 1.0;
   out_6458351489359701255[21] = 0.0;
   out_6458351489359701255[22] = 0.0;
   out_6458351489359701255[23] = 0.0;
   out_6458351489359701255[24] = 0.0;
   out_6458351489359701255[25] = 0.0;
   out_6458351489359701255[26] = 0.0;
   out_6458351489359701255[27] = 0.0;
   out_6458351489359701255[28] = 0.0;
   out_6458351489359701255[29] = 0.0;
   out_6458351489359701255[30] = 1.0;
   out_6458351489359701255[31] = 0.0;
   out_6458351489359701255[32] = 0.0;
   out_6458351489359701255[33] = 0.0;
   out_6458351489359701255[34] = 0.0;
   out_6458351489359701255[35] = 0.0;
   out_6458351489359701255[36] = 0.0;
   out_6458351489359701255[37] = 0.0;
   out_6458351489359701255[38] = 0.0;
   out_6458351489359701255[39] = 0.0;
   out_6458351489359701255[40] = 1.0;
   out_6458351489359701255[41] = 0.0;
   out_6458351489359701255[42] = 0.0;
   out_6458351489359701255[43] = 0.0;
   out_6458351489359701255[44] = 0.0;
   out_6458351489359701255[45] = 0.0;
   out_6458351489359701255[46] = 0.0;
   out_6458351489359701255[47] = 0.0;
   out_6458351489359701255[48] = 0.0;
   out_6458351489359701255[49] = 0.0;
   out_6458351489359701255[50] = 1.0;
   out_6458351489359701255[51] = 0.0;
   out_6458351489359701255[52] = 0.0;
   out_6458351489359701255[53] = 0.0;
   out_6458351489359701255[54] = 0.0;
   out_6458351489359701255[55] = 0.0;
   out_6458351489359701255[56] = 0.0;
   out_6458351489359701255[57] = 0.0;
   out_6458351489359701255[58] = 0.0;
   out_6458351489359701255[59] = 0.0;
   out_6458351489359701255[60] = 1.0;
   out_6458351489359701255[61] = 0.0;
   out_6458351489359701255[62] = 0.0;
   out_6458351489359701255[63] = 0.0;
   out_6458351489359701255[64] = 0.0;
   out_6458351489359701255[65] = 0.0;
   out_6458351489359701255[66] = 0.0;
   out_6458351489359701255[67] = 0.0;
   out_6458351489359701255[68] = 0.0;
   out_6458351489359701255[69] = 0.0;
   out_6458351489359701255[70] = 1.0;
   out_6458351489359701255[71] = 0.0;
   out_6458351489359701255[72] = 0.0;
   out_6458351489359701255[73] = 0.0;
   out_6458351489359701255[74] = 0.0;
   out_6458351489359701255[75] = 0.0;
   out_6458351489359701255[76] = 0.0;
   out_6458351489359701255[77] = 0.0;
   out_6458351489359701255[78] = 0.0;
   out_6458351489359701255[79] = 0.0;
   out_6458351489359701255[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3438822462853009167) {
   out_3438822462853009167[0] = state[0];
   out_3438822462853009167[1] = state[1];
   out_3438822462853009167[2] = state[2];
   out_3438822462853009167[3] = state[3];
   out_3438822462853009167[4] = state[4];
   out_3438822462853009167[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3438822462853009167[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3438822462853009167[7] = state[7];
   out_3438822462853009167[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2639522597858569052) {
   out_2639522597858569052[0] = 1;
   out_2639522597858569052[1] = 0;
   out_2639522597858569052[2] = 0;
   out_2639522597858569052[3] = 0;
   out_2639522597858569052[4] = 0;
   out_2639522597858569052[5] = 0;
   out_2639522597858569052[6] = 0;
   out_2639522597858569052[7] = 0;
   out_2639522597858569052[8] = 0;
   out_2639522597858569052[9] = 0;
   out_2639522597858569052[10] = 1;
   out_2639522597858569052[11] = 0;
   out_2639522597858569052[12] = 0;
   out_2639522597858569052[13] = 0;
   out_2639522597858569052[14] = 0;
   out_2639522597858569052[15] = 0;
   out_2639522597858569052[16] = 0;
   out_2639522597858569052[17] = 0;
   out_2639522597858569052[18] = 0;
   out_2639522597858569052[19] = 0;
   out_2639522597858569052[20] = 1;
   out_2639522597858569052[21] = 0;
   out_2639522597858569052[22] = 0;
   out_2639522597858569052[23] = 0;
   out_2639522597858569052[24] = 0;
   out_2639522597858569052[25] = 0;
   out_2639522597858569052[26] = 0;
   out_2639522597858569052[27] = 0;
   out_2639522597858569052[28] = 0;
   out_2639522597858569052[29] = 0;
   out_2639522597858569052[30] = 1;
   out_2639522597858569052[31] = 0;
   out_2639522597858569052[32] = 0;
   out_2639522597858569052[33] = 0;
   out_2639522597858569052[34] = 0;
   out_2639522597858569052[35] = 0;
   out_2639522597858569052[36] = 0;
   out_2639522597858569052[37] = 0;
   out_2639522597858569052[38] = 0;
   out_2639522597858569052[39] = 0;
   out_2639522597858569052[40] = 1;
   out_2639522597858569052[41] = 0;
   out_2639522597858569052[42] = 0;
   out_2639522597858569052[43] = 0;
   out_2639522597858569052[44] = 0;
   out_2639522597858569052[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2639522597858569052[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2639522597858569052[47] = -dt*stiffness_front*state[0]/state[1];
   out_2639522597858569052[48] = -dt*stiffness_front*state[0]/state[1];
   out_2639522597858569052[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2639522597858569052[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2639522597858569052[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2639522597858569052[52] = dt*stiffness_front*state[0]/state[1];
   out_2639522597858569052[53] = -9.8100000000000005*dt;
   out_2639522597858569052[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2639522597858569052[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2639522597858569052[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2639522597858569052[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2639522597858569052[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2639522597858569052[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2639522597858569052[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2639522597858569052[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2639522597858569052[62] = 0;
   out_2639522597858569052[63] = 0;
   out_2639522597858569052[64] = 0;
   out_2639522597858569052[65] = 0;
   out_2639522597858569052[66] = 0;
   out_2639522597858569052[67] = 0;
   out_2639522597858569052[68] = 0;
   out_2639522597858569052[69] = 0;
   out_2639522597858569052[70] = 1;
   out_2639522597858569052[71] = 0;
   out_2639522597858569052[72] = 0;
   out_2639522597858569052[73] = 0;
   out_2639522597858569052[74] = 0;
   out_2639522597858569052[75] = 0;
   out_2639522597858569052[76] = 0;
   out_2639522597858569052[77] = 0;
   out_2639522597858569052[78] = 0;
   out_2639522597858569052[79] = 0;
   out_2639522597858569052[80] = 1;
}
void h_25(double *state, double *unused, double *out_7336713836166449085) {
   out_7336713836166449085[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1554659664175036415) {
   out_1554659664175036415[0] = 0;
   out_1554659664175036415[1] = 0;
   out_1554659664175036415[2] = 0;
   out_1554659664175036415[3] = 0;
   out_1554659664175036415[4] = 0;
   out_1554659664175036415[5] = 0;
   out_1554659664175036415[6] = 1;
   out_1554659664175036415[7] = 0;
   out_1554659664175036415[8] = 0;
}
void h_24(double *state, double *unused, double *out_2017559469370932745) {
   out_2017559469370932745[0] = state[4];
   out_2017559469370932745[1] = state[5];
}
void H_24(double *state, double *unused, double *out_622554759432113558) {
   out_622554759432113558[0] = 0;
   out_622554759432113558[1] = 0;
   out_622554759432113558[2] = 0;
   out_622554759432113558[3] = 0;
   out_622554759432113558[4] = 1;
   out_622554759432113558[5] = 0;
   out_622554759432113558[6] = 0;
   out_622554759432113558[7] = 0;
   out_622554759432113558[8] = 0;
   out_622554759432113558[9] = 0;
   out_622554759432113558[10] = 0;
   out_622554759432113558[11] = 0;
   out_622554759432113558[12] = 0;
   out_622554759432113558[13] = 0;
   out_622554759432113558[14] = 1;
   out_622554759432113558[15] = 0;
   out_622554759432113558[16] = 0;
   out_622554759432113558[17] = 0;
}
void h_30(double *state, double *unused, double *out_6735295678553085531) {
   out_6735295678553085531[0] = state[4];
}
void H_30(double *state, double *unused, double *out_963673294332212212) {
   out_963673294332212212[0] = 0;
   out_963673294332212212[1] = 0;
   out_963673294332212212[2] = 0;
   out_963673294332212212[3] = 0;
   out_963673294332212212[4] = 1;
   out_963673294332212212[5] = 0;
   out_963673294332212212[6] = 0;
   out_963673294332212212[7] = 0;
   out_963673294332212212[8] = 0;
}
void h_26(double *state, double *unused, double *out_1509388462717760584) {
   out_1509388462717760584[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5296162983049092639) {
   out_5296162983049092639[0] = 0;
   out_5296162983049092639[1] = 0;
   out_5296162983049092639[2] = 0;
   out_5296162983049092639[3] = 0;
   out_5296162983049092639[4] = 0;
   out_5296162983049092639[5] = 0;
   out_5296162983049092639[6] = 0;
   out_5296162983049092639[7] = 1;
   out_5296162983049092639[8] = 0;
}
void h_27(double *state, double *unused, double *out_6108356969882256886) {
   out_6108356969882256886[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1211090017468212699) {
   out_1211090017468212699[0] = 0;
   out_1211090017468212699[1] = 0;
   out_1211090017468212699[2] = 0;
   out_1211090017468212699[3] = 1;
   out_1211090017468212699[4] = 0;
   out_1211090017468212699[5] = 0;
   out_1211090017468212699[6] = 0;
   out_1211090017468212699[7] = 0;
   out_1211090017468212699[8] = 0;
}
void h_29(double *state, double *unused, double *out_2470907441628234536) {
   out_2470907441628234536[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1473904638646604396) {
   out_1473904638646604396[0] = 0;
   out_1473904638646604396[1] = 1;
   out_1473904638646604396[2] = 0;
   out_1473904638646604396[3] = 0;
   out_1473904638646604396[4] = 0;
   out_1473904638646604396[5] = 0;
   out_1473904638646604396[6] = 0;
   out_1473904638646604396[7] = 0;
   out_1473904638646604396[8] = 0;
}
void h_28(double *state, double *unused, double *out_1486170940426148572) {
   out_1486170940426148572[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3608494378422926178) {
   out_3608494378422926178[0] = 1;
   out_3608494378422926178[1] = 0;
   out_3608494378422926178[2] = 0;
   out_3608494378422926178[3] = 0;
   out_3608494378422926178[4] = 0;
   out_3608494378422926178[5] = 0;
   out_3608494378422926178[6] = 0;
   out_3608494378422926178[7] = 0;
   out_3608494378422926178[8] = 0;
}
void h_31(double *state, double *unused, double *out_3346764980722430090) {
   out_3346764980722430090[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5922371085282444115) {
   out_5922371085282444115[0] = 0;
   out_5922371085282444115[1] = 0;
   out_5922371085282444115[2] = 0;
   out_5922371085282444115[3] = 0;
   out_5922371085282444115[4] = 0;
   out_5922371085282444115[5] = 0;
   out_5922371085282444115[6] = 0;
   out_5922371085282444115[7] = 0;
   out_5922371085282444115[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_2075065900998445253) {
  err_fun(nom_x, delta_x, out_2075065900998445253);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7927489542451981065) {
  inv_err_fun(nom_x, true_x, out_7927489542451981065);
}
void car_H_mod_fun(double *state, double *out_6458351489359701255) {
  H_mod_fun(state, out_6458351489359701255);
}
void car_f_fun(double *state, double dt, double *out_3438822462853009167) {
  f_fun(state,  dt, out_3438822462853009167);
}
void car_F_fun(double *state, double dt, double *out_2639522597858569052) {
  F_fun(state,  dt, out_2639522597858569052);
}
void car_h_25(double *state, double *unused, double *out_7336713836166449085) {
  h_25(state, unused, out_7336713836166449085);
}
void car_H_25(double *state, double *unused, double *out_1554659664175036415) {
  H_25(state, unused, out_1554659664175036415);
}
void car_h_24(double *state, double *unused, double *out_2017559469370932745) {
  h_24(state, unused, out_2017559469370932745);
}
void car_H_24(double *state, double *unused, double *out_622554759432113558) {
  H_24(state, unused, out_622554759432113558);
}
void car_h_30(double *state, double *unused, double *out_6735295678553085531) {
  h_30(state, unused, out_6735295678553085531);
}
void car_H_30(double *state, double *unused, double *out_963673294332212212) {
  H_30(state, unused, out_963673294332212212);
}
void car_h_26(double *state, double *unused, double *out_1509388462717760584) {
  h_26(state, unused, out_1509388462717760584);
}
void car_H_26(double *state, double *unused, double *out_5296162983049092639) {
  H_26(state, unused, out_5296162983049092639);
}
void car_h_27(double *state, double *unused, double *out_6108356969882256886) {
  h_27(state, unused, out_6108356969882256886);
}
void car_H_27(double *state, double *unused, double *out_1211090017468212699) {
  H_27(state, unused, out_1211090017468212699);
}
void car_h_29(double *state, double *unused, double *out_2470907441628234536) {
  h_29(state, unused, out_2470907441628234536);
}
void car_H_29(double *state, double *unused, double *out_1473904638646604396) {
  H_29(state, unused, out_1473904638646604396);
}
void car_h_28(double *state, double *unused, double *out_1486170940426148572) {
  h_28(state, unused, out_1486170940426148572);
}
void car_H_28(double *state, double *unused, double *out_3608494378422926178) {
  H_28(state, unused, out_3608494378422926178);
}
void car_h_31(double *state, double *unused, double *out_3346764980722430090) {
  h_31(state, unused, out_3346764980722430090);
}
void car_H_31(double *state, double *unused, double *out_5922371085282444115) {
  H_31(state, unused, out_5922371085282444115);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
