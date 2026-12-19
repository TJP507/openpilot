#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3726160678878386243) {
   out_3726160678878386243[0] = delta_x[0] + nom_x[0];
   out_3726160678878386243[1] = delta_x[1] + nom_x[1];
   out_3726160678878386243[2] = delta_x[2] + nom_x[2];
   out_3726160678878386243[3] = delta_x[3] + nom_x[3];
   out_3726160678878386243[4] = delta_x[4] + nom_x[4];
   out_3726160678878386243[5] = delta_x[5] + nom_x[5];
   out_3726160678878386243[6] = delta_x[6] + nom_x[6];
   out_3726160678878386243[7] = delta_x[7] + nom_x[7];
   out_3726160678878386243[8] = delta_x[8] + nom_x[8];
   out_3726160678878386243[9] = delta_x[9] + nom_x[9];
   out_3726160678878386243[10] = delta_x[10] + nom_x[10];
   out_3726160678878386243[11] = delta_x[11] + nom_x[11];
   out_3726160678878386243[12] = delta_x[12] + nom_x[12];
   out_3726160678878386243[13] = delta_x[13] + nom_x[13];
   out_3726160678878386243[14] = delta_x[14] + nom_x[14];
   out_3726160678878386243[15] = delta_x[15] + nom_x[15];
   out_3726160678878386243[16] = delta_x[16] + nom_x[16];
   out_3726160678878386243[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2155180200312793477) {
   out_2155180200312793477[0] = -nom_x[0] + true_x[0];
   out_2155180200312793477[1] = -nom_x[1] + true_x[1];
   out_2155180200312793477[2] = -nom_x[2] + true_x[2];
   out_2155180200312793477[3] = -nom_x[3] + true_x[3];
   out_2155180200312793477[4] = -nom_x[4] + true_x[4];
   out_2155180200312793477[5] = -nom_x[5] + true_x[5];
   out_2155180200312793477[6] = -nom_x[6] + true_x[6];
   out_2155180200312793477[7] = -nom_x[7] + true_x[7];
   out_2155180200312793477[8] = -nom_x[8] + true_x[8];
   out_2155180200312793477[9] = -nom_x[9] + true_x[9];
   out_2155180200312793477[10] = -nom_x[10] + true_x[10];
   out_2155180200312793477[11] = -nom_x[11] + true_x[11];
   out_2155180200312793477[12] = -nom_x[12] + true_x[12];
   out_2155180200312793477[13] = -nom_x[13] + true_x[13];
   out_2155180200312793477[14] = -nom_x[14] + true_x[14];
   out_2155180200312793477[15] = -nom_x[15] + true_x[15];
   out_2155180200312793477[16] = -nom_x[16] + true_x[16];
   out_2155180200312793477[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1509487654575086814) {
   out_1509487654575086814[0] = 1.0;
   out_1509487654575086814[1] = 0.0;
   out_1509487654575086814[2] = 0.0;
   out_1509487654575086814[3] = 0.0;
   out_1509487654575086814[4] = 0.0;
   out_1509487654575086814[5] = 0.0;
   out_1509487654575086814[6] = 0.0;
   out_1509487654575086814[7] = 0.0;
   out_1509487654575086814[8] = 0.0;
   out_1509487654575086814[9] = 0.0;
   out_1509487654575086814[10] = 0.0;
   out_1509487654575086814[11] = 0.0;
   out_1509487654575086814[12] = 0.0;
   out_1509487654575086814[13] = 0.0;
   out_1509487654575086814[14] = 0.0;
   out_1509487654575086814[15] = 0.0;
   out_1509487654575086814[16] = 0.0;
   out_1509487654575086814[17] = 0.0;
   out_1509487654575086814[18] = 0.0;
   out_1509487654575086814[19] = 1.0;
   out_1509487654575086814[20] = 0.0;
   out_1509487654575086814[21] = 0.0;
   out_1509487654575086814[22] = 0.0;
   out_1509487654575086814[23] = 0.0;
   out_1509487654575086814[24] = 0.0;
   out_1509487654575086814[25] = 0.0;
   out_1509487654575086814[26] = 0.0;
   out_1509487654575086814[27] = 0.0;
   out_1509487654575086814[28] = 0.0;
   out_1509487654575086814[29] = 0.0;
   out_1509487654575086814[30] = 0.0;
   out_1509487654575086814[31] = 0.0;
   out_1509487654575086814[32] = 0.0;
   out_1509487654575086814[33] = 0.0;
   out_1509487654575086814[34] = 0.0;
   out_1509487654575086814[35] = 0.0;
   out_1509487654575086814[36] = 0.0;
   out_1509487654575086814[37] = 0.0;
   out_1509487654575086814[38] = 1.0;
   out_1509487654575086814[39] = 0.0;
   out_1509487654575086814[40] = 0.0;
   out_1509487654575086814[41] = 0.0;
   out_1509487654575086814[42] = 0.0;
   out_1509487654575086814[43] = 0.0;
   out_1509487654575086814[44] = 0.0;
   out_1509487654575086814[45] = 0.0;
   out_1509487654575086814[46] = 0.0;
   out_1509487654575086814[47] = 0.0;
   out_1509487654575086814[48] = 0.0;
   out_1509487654575086814[49] = 0.0;
   out_1509487654575086814[50] = 0.0;
   out_1509487654575086814[51] = 0.0;
   out_1509487654575086814[52] = 0.0;
   out_1509487654575086814[53] = 0.0;
   out_1509487654575086814[54] = 0.0;
   out_1509487654575086814[55] = 0.0;
   out_1509487654575086814[56] = 0.0;
   out_1509487654575086814[57] = 1.0;
   out_1509487654575086814[58] = 0.0;
   out_1509487654575086814[59] = 0.0;
   out_1509487654575086814[60] = 0.0;
   out_1509487654575086814[61] = 0.0;
   out_1509487654575086814[62] = 0.0;
   out_1509487654575086814[63] = 0.0;
   out_1509487654575086814[64] = 0.0;
   out_1509487654575086814[65] = 0.0;
   out_1509487654575086814[66] = 0.0;
   out_1509487654575086814[67] = 0.0;
   out_1509487654575086814[68] = 0.0;
   out_1509487654575086814[69] = 0.0;
   out_1509487654575086814[70] = 0.0;
   out_1509487654575086814[71] = 0.0;
   out_1509487654575086814[72] = 0.0;
   out_1509487654575086814[73] = 0.0;
   out_1509487654575086814[74] = 0.0;
   out_1509487654575086814[75] = 0.0;
   out_1509487654575086814[76] = 1.0;
   out_1509487654575086814[77] = 0.0;
   out_1509487654575086814[78] = 0.0;
   out_1509487654575086814[79] = 0.0;
   out_1509487654575086814[80] = 0.0;
   out_1509487654575086814[81] = 0.0;
   out_1509487654575086814[82] = 0.0;
   out_1509487654575086814[83] = 0.0;
   out_1509487654575086814[84] = 0.0;
   out_1509487654575086814[85] = 0.0;
   out_1509487654575086814[86] = 0.0;
   out_1509487654575086814[87] = 0.0;
   out_1509487654575086814[88] = 0.0;
   out_1509487654575086814[89] = 0.0;
   out_1509487654575086814[90] = 0.0;
   out_1509487654575086814[91] = 0.0;
   out_1509487654575086814[92] = 0.0;
   out_1509487654575086814[93] = 0.0;
   out_1509487654575086814[94] = 0.0;
   out_1509487654575086814[95] = 1.0;
   out_1509487654575086814[96] = 0.0;
   out_1509487654575086814[97] = 0.0;
   out_1509487654575086814[98] = 0.0;
   out_1509487654575086814[99] = 0.0;
   out_1509487654575086814[100] = 0.0;
   out_1509487654575086814[101] = 0.0;
   out_1509487654575086814[102] = 0.0;
   out_1509487654575086814[103] = 0.0;
   out_1509487654575086814[104] = 0.0;
   out_1509487654575086814[105] = 0.0;
   out_1509487654575086814[106] = 0.0;
   out_1509487654575086814[107] = 0.0;
   out_1509487654575086814[108] = 0.0;
   out_1509487654575086814[109] = 0.0;
   out_1509487654575086814[110] = 0.0;
   out_1509487654575086814[111] = 0.0;
   out_1509487654575086814[112] = 0.0;
   out_1509487654575086814[113] = 0.0;
   out_1509487654575086814[114] = 1.0;
   out_1509487654575086814[115] = 0.0;
   out_1509487654575086814[116] = 0.0;
   out_1509487654575086814[117] = 0.0;
   out_1509487654575086814[118] = 0.0;
   out_1509487654575086814[119] = 0.0;
   out_1509487654575086814[120] = 0.0;
   out_1509487654575086814[121] = 0.0;
   out_1509487654575086814[122] = 0.0;
   out_1509487654575086814[123] = 0.0;
   out_1509487654575086814[124] = 0.0;
   out_1509487654575086814[125] = 0.0;
   out_1509487654575086814[126] = 0.0;
   out_1509487654575086814[127] = 0.0;
   out_1509487654575086814[128] = 0.0;
   out_1509487654575086814[129] = 0.0;
   out_1509487654575086814[130] = 0.0;
   out_1509487654575086814[131] = 0.0;
   out_1509487654575086814[132] = 0.0;
   out_1509487654575086814[133] = 1.0;
   out_1509487654575086814[134] = 0.0;
   out_1509487654575086814[135] = 0.0;
   out_1509487654575086814[136] = 0.0;
   out_1509487654575086814[137] = 0.0;
   out_1509487654575086814[138] = 0.0;
   out_1509487654575086814[139] = 0.0;
   out_1509487654575086814[140] = 0.0;
   out_1509487654575086814[141] = 0.0;
   out_1509487654575086814[142] = 0.0;
   out_1509487654575086814[143] = 0.0;
   out_1509487654575086814[144] = 0.0;
   out_1509487654575086814[145] = 0.0;
   out_1509487654575086814[146] = 0.0;
   out_1509487654575086814[147] = 0.0;
   out_1509487654575086814[148] = 0.0;
   out_1509487654575086814[149] = 0.0;
   out_1509487654575086814[150] = 0.0;
   out_1509487654575086814[151] = 0.0;
   out_1509487654575086814[152] = 1.0;
   out_1509487654575086814[153] = 0.0;
   out_1509487654575086814[154] = 0.0;
   out_1509487654575086814[155] = 0.0;
   out_1509487654575086814[156] = 0.0;
   out_1509487654575086814[157] = 0.0;
   out_1509487654575086814[158] = 0.0;
   out_1509487654575086814[159] = 0.0;
   out_1509487654575086814[160] = 0.0;
   out_1509487654575086814[161] = 0.0;
   out_1509487654575086814[162] = 0.0;
   out_1509487654575086814[163] = 0.0;
   out_1509487654575086814[164] = 0.0;
   out_1509487654575086814[165] = 0.0;
   out_1509487654575086814[166] = 0.0;
   out_1509487654575086814[167] = 0.0;
   out_1509487654575086814[168] = 0.0;
   out_1509487654575086814[169] = 0.0;
   out_1509487654575086814[170] = 0.0;
   out_1509487654575086814[171] = 1.0;
   out_1509487654575086814[172] = 0.0;
   out_1509487654575086814[173] = 0.0;
   out_1509487654575086814[174] = 0.0;
   out_1509487654575086814[175] = 0.0;
   out_1509487654575086814[176] = 0.0;
   out_1509487654575086814[177] = 0.0;
   out_1509487654575086814[178] = 0.0;
   out_1509487654575086814[179] = 0.0;
   out_1509487654575086814[180] = 0.0;
   out_1509487654575086814[181] = 0.0;
   out_1509487654575086814[182] = 0.0;
   out_1509487654575086814[183] = 0.0;
   out_1509487654575086814[184] = 0.0;
   out_1509487654575086814[185] = 0.0;
   out_1509487654575086814[186] = 0.0;
   out_1509487654575086814[187] = 0.0;
   out_1509487654575086814[188] = 0.0;
   out_1509487654575086814[189] = 0.0;
   out_1509487654575086814[190] = 1.0;
   out_1509487654575086814[191] = 0.0;
   out_1509487654575086814[192] = 0.0;
   out_1509487654575086814[193] = 0.0;
   out_1509487654575086814[194] = 0.0;
   out_1509487654575086814[195] = 0.0;
   out_1509487654575086814[196] = 0.0;
   out_1509487654575086814[197] = 0.0;
   out_1509487654575086814[198] = 0.0;
   out_1509487654575086814[199] = 0.0;
   out_1509487654575086814[200] = 0.0;
   out_1509487654575086814[201] = 0.0;
   out_1509487654575086814[202] = 0.0;
   out_1509487654575086814[203] = 0.0;
   out_1509487654575086814[204] = 0.0;
   out_1509487654575086814[205] = 0.0;
   out_1509487654575086814[206] = 0.0;
   out_1509487654575086814[207] = 0.0;
   out_1509487654575086814[208] = 0.0;
   out_1509487654575086814[209] = 1.0;
   out_1509487654575086814[210] = 0.0;
   out_1509487654575086814[211] = 0.0;
   out_1509487654575086814[212] = 0.0;
   out_1509487654575086814[213] = 0.0;
   out_1509487654575086814[214] = 0.0;
   out_1509487654575086814[215] = 0.0;
   out_1509487654575086814[216] = 0.0;
   out_1509487654575086814[217] = 0.0;
   out_1509487654575086814[218] = 0.0;
   out_1509487654575086814[219] = 0.0;
   out_1509487654575086814[220] = 0.0;
   out_1509487654575086814[221] = 0.0;
   out_1509487654575086814[222] = 0.0;
   out_1509487654575086814[223] = 0.0;
   out_1509487654575086814[224] = 0.0;
   out_1509487654575086814[225] = 0.0;
   out_1509487654575086814[226] = 0.0;
   out_1509487654575086814[227] = 0.0;
   out_1509487654575086814[228] = 1.0;
   out_1509487654575086814[229] = 0.0;
   out_1509487654575086814[230] = 0.0;
   out_1509487654575086814[231] = 0.0;
   out_1509487654575086814[232] = 0.0;
   out_1509487654575086814[233] = 0.0;
   out_1509487654575086814[234] = 0.0;
   out_1509487654575086814[235] = 0.0;
   out_1509487654575086814[236] = 0.0;
   out_1509487654575086814[237] = 0.0;
   out_1509487654575086814[238] = 0.0;
   out_1509487654575086814[239] = 0.0;
   out_1509487654575086814[240] = 0.0;
   out_1509487654575086814[241] = 0.0;
   out_1509487654575086814[242] = 0.0;
   out_1509487654575086814[243] = 0.0;
   out_1509487654575086814[244] = 0.0;
   out_1509487654575086814[245] = 0.0;
   out_1509487654575086814[246] = 0.0;
   out_1509487654575086814[247] = 1.0;
   out_1509487654575086814[248] = 0.0;
   out_1509487654575086814[249] = 0.0;
   out_1509487654575086814[250] = 0.0;
   out_1509487654575086814[251] = 0.0;
   out_1509487654575086814[252] = 0.0;
   out_1509487654575086814[253] = 0.0;
   out_1509487654575086814[254] = 0.0;
   out_1509487654575086814[255] = 0.0;
   out_1509487654575086814[256] = 0.0;
   out_1509487654575086814[257] = 0.0;
   out_1509487654575086814[258] = 0.0;
   out_1509487654575086814[259] = 0.0;
   out_1509487654575086814[260] = 0.0;
   out_1509487654575086814[261] = 0.0;
   out_1509487654575086814[262] = 0.0;
   out_1509487654575086814[263] = 0.0;
   out_1509487654575086814[264] = 0.0;
   out_1509487654575086814[265] = 0.0;
   out_1509487654575086814[266] = 1.0;
   out_1509487654575086814[267] = 0.0;
   out_1509487654575086814[268] = 0.0;
   out_1509487654575086814[269] = 0.0;
   out_1509487654575086814[270] = 0.0;
   out_1509487654575086814[271] = 0.0;
   out_1509487654575086814[272] = 0.0;
   out_1509487654575086814[273] = 0.0;
   out_1509487654575086814[274] = 0.0;
   out_1509487654575086814[275] = 0.0;
   out_1509487654575086814[276] = 0.0;
   out_1509487654575086814[277] = 0.0;
   out_1509487654575086814[278] = 0.0;
   out_1509487654575086814[279] = 0.0;
   out_1509487654575086814[280] = 0.0;
   out_1509487654575086814[281] = 0.0;
   out_1509487654575086814[282] = 0.0;
   out_1509487654575086814[283] = 0.0;
   out_1509487654575086814[284] = 0.0;
   out_1509487654575086814[285] = 1.0;
   out_1509487654575086814[286] = 0.0;
   out_1509487654575086814[287] = 0.0;
   out_1509487654575086814[288] = 0.0;
   out_1509487654575086814[289] = 0.0;
   out_1509487654575086814[290] = 0.0;
   out_1509487654575086814[291] = 0.0;
   out_1509487654575086814[292] = 0.0;
   out_1509487654575086814[293] = 0.0;
   out_1509487654575086814[294] = 0.0;
   out_1509487654575086814[295] = 0.0;
   out_1509487654575086814[296] = 0.0;
   out_1509487654575086814[297] = 0.0;
   out_1509487654575086814[298] = 0.0;
   out_1509487654575086814[299] = 0.0;
   out_1509487654575086814[300] = 0.0;
   out_1509487654575086814[301] = 0.0;
   out_1509487654575086814[302] = 0.0;
   out_1509487654575086814[303] = 0.0;
   out_1509487654575086814[304] = 1.0;
   out_1509487654575086814[305] = 0.0;
   out_1509487654575086814[306] = 0.0;
   out_1509487654575086814[307] = 0.0;
   out_1509487654575086814[308] = 0.0;
   out_1509487654575086814[309] = 0.0;
   out_1509487654575086814[310] = 0.0;
   out_1509487654575086814[311] = 0.0;
   out_1509487654575086814[312] = 0.0;
   out_1509487654575086814[313] = 0.0;
   out_1509487654575086814[314] = 0.0;
   out_1509487654575086814[315] = 0.0;
   out_1509487654575086814[316] = 0.0;
   out_1509487654575086814[317] = 0.0;
   out_1509487654575086814[318] = 0.0;
   out_1509487654575086814[319] = 0.0;
   out_1509487654575086814[320] = 0.0;
   out_1509487654575086814[321] = 0.0;
   out_1509487654575086814[322] = 0.0;
   out_1509487654575086814[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7482202342695949568) {
   out_7482202342695949568[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7482202342695949568[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7482202342695949568[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7482202342695949568[3] = dt*state[12] + state[3];
   out_7482202342695949568[4] = dt*state[13] + state[4];
   out_7482202342695949568[5] = dt*state[14] + state[5];
   out_7482202342695949568[6] = state[6];
   out_7482202342695949568[7] = state[7];
   out_7482202342695949568[8] = state[8];
   out_7482202342695949568[9] = state[9];
   out_7482202342695949568[10] = state[10];
   out_7482202342695949568[11] = state[11];
   out_7482202342695949568[12] = state[12];
   out_7482202342695949568[13] = state[13];
   out_7482202342695949568[14] = state[14];
   out_7482202342695949568[15] = state[15];
   out_7482202342695949568[16] = state[16];
   out_7482202342695949568[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2369821553326384413) {
   out_2369821553326384413[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2369821553326384413[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2369821553326384413[2] = 0;
   out_2369821553326384413[3] = 0;
   out_2369821553326384413[4] = 0;
   out_2369821553326384413[5] = 0;
   out_2369821553326384413[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2369821553326384413[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2369821553326384413[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2369821553326384413[9] = 0;
   out_2369821553326384413[10] = 0;
   out_2369821553326384413[11] = 0;
   out_2369821553326384413[12] = 0;
   out_2369821553326384413[13] = 0;
   out_2369821553326384413[14] = 0;
   out_2369821553326384413[15] = 0;
   out_2369821553326384413[16] = 0;
   out_2369821553326384413[17] = 0;
   out_2369821553326384413[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2369821553326384413[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2369821553326384413[20] = 0;
   out_2369821553326384413[21] = 0;
   out_2369821553326384413[22] = 0;
   out_2369821553326384413[23] = 0;
   out_2369821553326384413[24] = 0;
   out_2369821553326384413[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2369821553326384413[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2369821553326384413[27] = 0;
   out_2369821553326384413[28] = 0;
   out_2369821553326384413[29] = 0;
   out_2369821553326384413[30] = 0;
   out_2369821553326384413[31] = 0;
   out_2369821553326384413[32] = 0;
   out_2369821553326384413[33] = 0;
   out_2369821553326384413[34] = 0;
   out_2369821553326384413[35] = 0;
   out_2369821553326384413[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2369821553326384413[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2369821553326384413[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2369821553326384413[39] = 0;
   out_2369821553326384413[40] = 0;
   out_2369821553326384413[41] = 0;
   out_2369821553326384413[42] = 0;
   out_2369821553326384413[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2369821553326384413[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2369821553326384413[45] = 0;
   out_2369821553326384413[46] = 0;
   out_2369821553326384413[47] = 0;
   out_2369821553326384413[48] = 0;
   out_2369821553326384413[49] = 0;
   out_2369821553326384413[50] = 0;
   out_2369821553326384413[51] = 0;
   out_2369821553326384413[52] = 0;
   out_2369821553326384413[53] = 0;
   out_2369821553326384413[54] = 0;
   out_2369821553326384413[55] = 0;
   out_2369821553326384413[56] = 0;
   out_2369821553326384413[57] = 1;
   out_2369821553326384413[58] = 0;
   out_2369821553326384413[59] = 0;
   out_2369821553326384413[60] = 0;
   out_2369821553326384413[61] = 0;
   out_2369821553326384413[62] = 0;
   out_2369821553326384413[63] = 0;
   out_2369821553326384413[64] = 0;
   out_2369821553326384413[65] = 0;
   out_2369821553326384413[66] = dt;
   out_2369821553326384413[67] = 0;
   out_2369821553326384413[68] = 0;
   out_2369821553326384413[69] = 0;
   out_2369821553326384413[70] = 0;
   out_2369821553326384413[71] = 0;
   out_2369821553326384413[72] = 0;
   out_2369821553326384413[73] = 0;
   out_2369821553326384413[74] = 0;
   out_2369821553326384413[75] = 0;
   out_2369821553326384413[76] = 1;
   out_2369821553326384413[77] = 0;
   out_2369821553326384413[78] = 0;
   out_2369821553326384413[79] = 0;
   out_2369821553326384413[80] = 0;
   out_2369821553326384413[81] = 0;
   out_2369821553326384413[82] = 0;
   out_2369821553326384413[83] = 0;
   out_2369821553326384413[84] = 0;
   out_2369821553326384413[85] = dt;
   out_2369821553326384413[86] = 0;
   out_2369821553326384413[87] = 0;
   out_2369821553326384413[88] = 0;
   out_2369821553326384413[89] = 0;
   out_2369821553326384413[90] = 0;
   out_2369821553326384413[91] = 0;
   out_2369821553326384413[92] = 0;
   out_2369821553326384413[93] = 0;
   out_2369821553326384413[94] = 0;
   out_2369821553326384413[95] = 1;
   out_2369821553326384413[96] = 0;
   out_2369821553326384413[97] = 0;
   out_2369821553326384413[98] = 0;
   out_2369821553326384413[99] = 0;
   out_2369821553326384413[100] = 0;
   out_2369821553326384413[101] = 0;
   out_2369821553326384413[102] = 0;
   out_2369821553326384413[103] = 0;
   out_2369821553326384413[104] = dt;
   out_2369821553326384413[105] = 0;
   out_2369821553326384413[106] = 0;
   out_2369821553326384413[107] = 0;
   out_2369821553326384413[108] = 0;
   out_2369821553326384413[109] = 0;
   out_2369821553326384413[110] = 0;
   out_2369821553326384413[111] = 0;
   out_2369821553326384413[112] = 0;
   out_2369821553326384413[113] = 0;
   out_2369821553326384413[114] = 1;
   out_2369821553326384413[115] = 0;
   out_2369821553326384413[116] = 0;
   out_2369821553326384413[117] = 0;
   out_2369821553326384413[118] = 0;
   out_2369821553326384413[119] = 0;
   out_2369821553326384413[120] = 0;
   out_2369821553326384413[121] = 0;
   out_2369821553326384413[122] = 0;
   out_2369821553326384413[123] = 0;
   out_2369821553326384413[124] = 0;
   out_2369821553326384413[125] = 0;
   out_2369821553326384413[126] = 0;
   out_2369821553326384413[127] = 0;
   out_2369821553326384413[128] = 0;
   out_2369821553326384413[129] = 0;
   out_2369821553326384413[130] = 0;
   out_2369821553326384413[131] = 0;
   out_2369821553326384413[132] = 0;
   out_2369821553326384413[133] = 1;
   out_2369821553326384413[134] = 0;
   out_2369821553326384413[135] = 0;
   out_2369821553326384413[136] = 0;
   out_2369821553326384413[137] = 0;
   out_2369821553326384413[138] = 0;
   out_2369821553326384413[139] = 0;
   out_2369821553326384413[140] = 0;
   out_2369821553326384413[141] = 0;
   out_2369821553326384413[142] = 0;
   out_2369821553326384413[143] = 0;
   out_2369821553326384413[144] = 0;
   out_2369821553326384413[145] = 0;
   out_2369821553326384413[146] = 0;
   out_2369821553326384413[147] = 0;
   out_2369821553326384413[148] = 0;
   out_2369821553326384413[149] = 0;
   out_2369821553326384413[150] = 0;
   out_2369821553326384413[151] = 0;
   out_2369821553326384413[152] = 1;
   out_2369821553326384413[153] = 0;
   out_2369821553326384413[154] = 0;
   out_2369821553326384413[155] = 0;
   out_2369821553326384413[156] = 0;
   out_2369821553326384413[157] = 0;
   out_2369821553326384413[158] = 0;
   out_2369821553326384413[159] = 0;
   out_2369821553326384413[160] = 0;
   out_2369821553326384413[161] = 0;
   out_2369821553326384413[162] = 0;
   out_2369821553326384413[163] = 0;
   out_2369821553326384413[164] = 0;
   out_2369821553326384413[165] = 0;
   out_2369821553326384413[166] = 0;
   out_2369821553326384413[167] = 0;
   out_2369821553326384413[168] = 0;
   out_2369821553326384413[169] = 0;
   out_2369821553326384413[170] = 0;
   out_2369821553326384413[171] = 1;
   out_2369821553326384413[172] = 0;
   out_2369821553326384413[173] = 0;
   out_2369821553326384413[174] = 0;
   out_2369821553326384413[175] = 0;
   out_2369821553326384413[176] = 0;
   out_2369821553326384413[177] = 0;
   out_2369821553326384413[178] = 0;
   out_2369821553326384413[179] = 0;
   out_2369821553326384413[180] = 0;
   out_2369821553326384413[181] = 0;
   out_2369821553326384413[182] = 0;
   out_2369821553326384413[183] = 0;
   out_2369821553326384413[184] = 0;
   out_2369821553326384413[185] = 0;
   out_2369821553326384413[186] = 0;
   out_2369821553326384413[187] = 0;
   out_2369821553326384413[188] = 0;
   out_2369821553326384413[189] = 0;
   out_2369821553326384413[190] = 1;
   out_2369821553326384413[191] = 0;
   out_2369821553326384413[192] = 0;
   out_2369821553326384413[193] = 0;
   out_2369821553326384413[194] = 0;
   out_2369821553326384413[195] = 0;
   out_2369821553326384413[196] = 0;
   out_2369821553326384413[197] = 0;
   out_2369821553326384413[198] = 0;
   out_2369821553326384413[199] = 0;
   out_2369821553326384413[200] = 0;
   out_2369821553326384413[201] = 0;
   out_2369821553326384413[202] = 0;
   out_2369821553326384413[203] = 0;
   out_2369821553326384413[204] = 0;
   out_2369821553326384413[205] = 0;
   out_2369821553326384413[206] = 0;
   out_2369821553326384413[207] = 0;
   out_2369821553326384413[208] = 0;
   out_2369821553326384413[209] = 1;
   out_2369821553326384413[210] = 0;
   out_2369821553326384413[211] = 0;
   out_2369821553326384413[212] = 0;
   out_2369821553326384413[213] = 0;
   out_2369821553326384413[214] = 0;
   out_2369821553326384413[215] = 0;
   out_2369821553326384413[216] = 0;
   out_2369821553326384413[217] = 0;
   out_2369821553326384413[218] = 0;
   out_2369821553326384413[219] = 0;
   out_2369821553326384413[220] = 0;
   out_2369821553326384413[221] = 0;
   out_2369821553326384413[222] = 0;
   out_2369821553326384413[223] = 0;
   out_2369821553326384413[224] = 0;
   out_2369821553326384413[225] = 0;
   out_2369821553326384413[226] = 0;
   out_2369821553326384413[227] = 0;
   out_2369821553326384413[228] = 1;
   out_2369821553326384413[229] = 0;
   out_2369821553326384413[230] = 0;
   out_2369821553326384413[231] = 0;
   out_2369821553326384413[232] = 0;
   out_2369821553326384413[233] = 0;
   out_2369821553326384413[234] = 0;
   out_2369821553326384413[235] = 0;
   out_2369821553326384413[236] = 0;
   out_2369821553326384413[237] = 0;
   out_2369821553326384413[238] = 0;
   out_2369821553326384413[239] = 0;
   out_2369821553326384413[240] = 0;
   out_2369821553326384413[241] = 0;
   out_2369821553326384413[242] = 0;
   out_2369821553326384413[243] = 0;
   out_2369821553326384413[244] = 0;
   out_2369821553326384413[245] = 0;
   out_2369821553326384413[246] = 0;
   out_2369821553326384413[247] = 1;
   out_2369821553326384413[248] = 0;
   out_2369821553326384413[249] = 0;
   out_2369821553326384413[250] = 0;
   out_2369821553326384413[251] = 0;
   out_2369821553326384413[252] = 0;
   out_2369821553326384413[253] = 0;
   out_2369821553326384413[254] = 0;
   out_2369821553326384413[255] = 0;
   out_2369821553326384413[256] = 0;
   out_2369821553326384413[257] = 0;
   out_2369821553326384413[258] = 0;
   out_2369821553326384413[259] = 0;
   out_2369821553326384413[260] = 0;
   out_2369821553326384413[261] = 0;
   out_2369821553326384413[262] = 0;
   out_2369821553326384413[263] = 0;
   out_2369821553326384413[264] = 0;
   out_2369821553326384413[265] = 0;
   out_2369821553326384413[266] = 1;
   out_2369821553326384413[267] = 0;
   out_2369821553326384413[268] = 0;
   out_2369821553326384413[269] = 0;
   out_2369821553326384413[270] = 0;
   out_2369821553326384413[271] = 0;
   out_2369821553326384413[272] = 0;
   out_2369821553326384413[273] = 0;
   out_2369821553326384413[274] = 0;
   out_2369821553326384413[275] = 0;
   out_2369821553326384413[276] = 0;
   out_2369821553326384413[277] = 0;
   out_2369821553326384413[278] = 0;
   out_2369821553326384413[279] = 0;
   out_2369821553326384413[280] = 0;
   out_2369821553326384413[281] = 0;
   out_2369821553326384413[282] = 0;
   out_2369821553326384413[283] = 0;
   out_2369821553326384413[284] = 0;
   out_2369821553326384413[285] = 1;
   out_2369821553326384413[286] = 0;
   out_2369821553326384413[287] = 0;
   out_2369821553326384413[288] = 0;
   out_2369821553326384413[289] = 0;
   out_2369821553326384413[290] = 0;
   out_2369821553326384413[291] = 0;
   out_2369821553326384413[292] = 0;
   out_2369821553326384413[293] = 0;
   out_2369821553326384413[294] = 0;
   out_2369821553326384413[295] = 0;
   out_2369821553326384413[296] = 0;
   out_2369821553326384413[297] = 0;
   out_2369821553326384413[298] = 0;
   out_2369821553326384413[299] = 0;
   out_2369821553326384413[300] = 0;
   out_2369821553326384413[301] = 0;
   out_2369821553326384413[302] = 0;
   out_2369821553326384413[303] = 0;
   out_2369821553326384413[304] = 1;
   out_2369821553326384413[305] = 0;
   out_2369821553326384413[306] = 0;
   out_2369821553326384413[307] = 0;
   out_2369821553326384413[308] = 0;
   out_2369821553326384413[309] = 0;
   out_2369821553326384413[310] = 0;
   out_2369821553326384413[311] = 0;
   out_2369821553326384413[312] = 0;
   out_2369821553326384413[313] = 0;
   out_2369821553326384413[314] = 0;
   out_2369821553326384413[315] = 0;
   out_2369821553326384413[316] = 0;
   out_2369821553326384413[317] = 0;
   out_2369821553326384413[318] = 0;
   out_2369821553326384413[319] = 0;
   out_2369821553326384413[320] = 0;
   out_2369821553326384413[321] = 0;
   out_2369821553326384413[322] = 0;
   out_2369821553326384413[323] = 1;
}
void h_4(double *state, double *unused, double *out_6427218701964071028) {
   out_6427218701964071028[0] = state[6] + state[9];
   out_6427218701964071028[1] = state[7] + state[10];
   out_6427218701964071028[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4338594152176871907) {
   out_4338594152176871907[0] = 0;
   out_4338594152176871907[1] = 0;
   out_4338594152176871907[2] = 0;
   out_4338594152176871907[3] = 0;
   out_4338594152176871907[4] = 0;
   out_4338594152176871907[5] = 0;
   out_4338594152176871907[6] = 1;
   out_4338594152176871907[7] = 0;
   out_4338594152176871907[8] = 0;
   out_4338594152176871907[9] = 1;
   out_4338594152176871907[10] = 0;
   out_4338594152176871907[11] = 0;
   out_4338594152176871907[12] = 0;
   out_4338594152176871907[13] = 0;
   out_4338594152176871907[14] = 0;
   out_4338594152176871907[15] = 0;
   out_4338594152176871907[16] = 0;
   out_4338594152176871907[17] = 0;
   out_4338594152176871907[18] = 0;
   out_4338594152176871907[19] = 0;
   out_4338594152176871907[20] = 0;
   out_4338594152176871907[21] = 0;
   out_4338594152176871907[22] = 0;
   out_4338594152176871907[23] = 0;
   out_4338594152176871907[24] = 0;
   out_4338594152176871907[25] = 1;
   out_4338594152176871907[26] = 0;
   out_4338594152176871907[27] = 0;
   out_4338594152176871907[28] = 1;
   out_4338594152176871907[29] = 0;
   out_4338594152176871907[30] = 0;
   out_4338594152176871907[31] = 0;
   out_4338594152176871907[32] = 0;
   out_4338594152176871907[33] = 0;
   out_4338594152176871907[34] = 0;
   out_4338594152176871907[35] = 0;
   out_4338594152176871907[36] = 0;
   out_4338594152176871907[37] = 0;
   out_4338594152176871907[38] = 0;
   out_4338594152176871907[39] = 0;
   out_4338594152176871907[40] = 0;
   out_4338594152176871907[41] = 0;
   out_4338594152176871907[42] = 0;
   out_4338594152176871907[43] = 0;
   out_4338594152176871907[44] = 1;
   out_4338594152176871907[45] = 0;
   out_4338594152176871907[46] = 0;
   out_4338594152176871907[47] = 1;
   out_4338594152176871907[48] = 0;
   out_4338594152176871907[49] = 0;
   out_4338594152176871907[50] = 0;
   out_4338594152176871907[51] = 0;
   out_4338594152176871907[52] = 0;
   out_4338594152176871907[53] = 0;
}
void h_10(double *state, double *unused, double *out_3349948941358678945) {
   out_3349948941358678945[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3349948941358678945[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3349948941358678945[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5167369594330792195) {
   out_5167369594330792195[0] = 0;
   out_5167369594330792195[1] = 9.8100000000000005*cos(state[1]);
   out_5167369594330792195[2] = 0;
   out_5167369594330792195[3] = 0;
   out_5167369594330792195[4] = -state[8];
   out_5167369594330792195[5] = state[7];
   out_5167369594330792195[6] = 0;
   out_5167369594330792195[7] = state[5];
   out_5167369594330792195[8] = -state[4];
   out_5167369594330792195[9] = 0;
   out_5167369594330792195[10] = 0;
   out_5167369594330792195[11] = 0;
   out_5167369594330792195[12] = 1;
   out_5167369594330792195[13] = 0;
   out_5167369594330792195[14] = 0;
   out_5167369594330792195[15] = 1;
   out_5167369594330792195[16] = 0;
   out_5167369594330792195[17] = 0;
   out_5167369594330792195[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5167369594330792195[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5167369594330792195[20] = 0;
   out_5167369594330792195[21] = state[8];
   out_5167369594330792195[22] = 0;
   out_5167369594330792195[23] = -state[6];
   out_5167369594330792195[24] = -state[5];
   out_5167369594330792195[25] = 0;
   out_5167369594330792195[26] = state[3];
   out_5167369594330792195[27] = 0;
   out_5167369594330792195[28] = 0;
   out_5167369594330792195[29] = 0;
   out_5167369594330792195[30] = 0;
   out_5167369594330792195[31] = 1;
   out_5167369594330792195[32] = 0;
   out_5167369594330792195[33] = 0;
   out_5167369594330792195[34] = 1;
   out_5167369594330792195[35] = 0;
   out_5167369594330792195[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5167369594330792195[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5167369594330792195[38] = 0;
   out_5167369594330792195[39] = -state[7];
   out_5167369594330792195[40] = state[6];
   out_5167369594330792195[41] = 0;
   out_5167369594330792195[42] = state[4];
   out_5167369594330792195[43] = -state[3];
   out_5167369594330792195[44] = 0;
   out_5167369594330792195[45] = 0;
   out_5167369594330792195[46] = 0;
   out_5167369594330792195[47] = 0;
   out_5167369594330792195[48] = 0;
   out_5167369594330792195[49] = 0;
   out_5167369594330792195[50] = 1;
   out_5167369594330792195[51] = 0;
   out_5167369594330792195[52] = 0;
   out_5167369594330792195[53] = 1;
}
void h_13(double *state, double *unused, double *out_9185091451685157654) {
   out_9185091451685157654[0] = state[3];
   out_9185091451685157654[1] = state[4];
   out_9185091451685157654[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1126320326844539106) {
   out_1126320326844539106[0] = 0;
   out_1126320326844539106[1] = 0;
   out_1126320326844539106[2] = 0;
   out_1126320326844539106[3] = 1;
   out_1126320326844539106[4] = 0;
   out_1126320326844539106[5] = 0;
   out_1126320326844539106[6] = 0;
   out_1126320326844539106[7] = 0;
   out_1126320326844539106[8] = 0;
   out_1126320326844539106[9] = 0;
   out_1126320326844539106[10] = 0;
   out_1126320326844539106[11] = 0;
   out_1126320326844539106[12] = 0;
   out_1126320326844539106[13] = 0;
   out_1126320326844539106[14] = 0;
   out_1126320326844539106[15] = 0;
   out_1126320326844539106[16] = 0;
   out_1126320326844539106[17] = 0;
   out_1126320326844539106[18] = 0;
   out_1126320326844539106[19] = 0;
   out_1126320326844539106[20] = 0;
   out_1126320326844539106[21] = 0;
   out_1126320326844539106[22] = 1;
   out_1126320326844539106[23] = 0;
   out_1126320326844539106[24] = 0;
   out_1126320326844539106[25] = 0;
   out_1126320326844539106[26] = 0;
   out_1126320326844539106[27] = 0;
   out_1126320326844539106[28] = 0;
   out_1126320326844539106[29] = 0;
   out_1126320326844539106[30] = 0;
   out_1126320326844539106[31] = 0;
   out_1126320326844539106[32] = 0;
   out_1126320326844539106[33] = 0;
   out_1126320326844539106[34] = 0;
   out_1126320326844539106[35] = 0;
   out_1126320326844539106[36] = 0;
   out_1126320326844539106[37] = 0;
   out_1126320326844539106[38] = 0;
   out_1126320326844539106[39] = 0;
   out_1126320326844539106[40] = 0;
   out_1126320326844539106[41] = 1;
   out_1126320326844539106[42] = 0;
   out_1126320326844539106[43] = 0;
   out_1126320326844539106[44] = 0;
   out_1126320326844539106[45] = 0;
   out_1126320326844539106[46] = 0;
   out_1126320326844539106[47] = 0;
   out_1126320326844539106[48] = 0;
   out_1126320326844539106[49] = 0;
   out_1126320326844539106[50] = 0;
   out_1126320326844539106[51] = 0;
   out_1126320326844539106[52] = 0;
   out_1126320326844539106[53] = 0;
}
void h_14(double *state, double *unused, double *out_6619584203704594921) {
   out_6619584203704594921[0] = state[6];
   out_6619584203704594921[1] = state[7];
   out_6619584203704594921[2] = state[8];
}
void H_14(double *state, double *unused, double *out_375353295837387378) {
   out_375353295837387378[0] = 0;
   out_375353295837387378[1] = 0;
   out_375353295837387378[2] = 0;
   out_375353295837387378[3] = 0;
   out_375353295837387378[4] = 0;
   out_375353295837387378[5] = 0;
   out_375353295837387378[6] = 1;
   out_375353295837387378[7] = 0;
   out_375353295837387378[8] = 0;
   out_375353295837387378[9] = 0;
   out_375353295837387378[10] = 0;
   out_375353295837387378[11] = 0;
   out_375353295837387378[12] = 0;
   out_375353295837387378[13] = 0;
   out_375353295837387378[14] = 0;
   out_375353295837387378[15] = 0;
   out_375353295837387378[16] = 0;
   out_375353295837387378[17] = 0;
   out_375353295837387378[18] = 0;
   out_375353295837387378[19] = 0;
   out_375353295837387378[20] = 0;
   out_375353295837387378[21] = 0;
   out_375353295837387378[22] = 0;
   out_375353295837387378[23] = 0;
   out_375353295837387378[24] = 0;
   out_375353295837387378[25] = 1;
   out_375353295837387378[26] = 0;
   out_375353295837387378[27] = 0;
   out_375353295837387378[28] = 0;
   out_375353295837387378[29] = 0;
   out_375353295837387378[30] = 0;
   out_375353295837387378[31] = 0;
   out_375353295837387378[32] = 0;
   out_375353295837387378[33] = 0;
   out_375353295837387378[34] = 0;
   out_375353295837387378[35] = 0;
   out_375353295837387378[36] = 0;
   out_375353295837387378[37] = 0;
   out_375353295837387378[38] = 0;
   out_375353295837387378[39] = 0;
   out_375353295837387378[40] = 0;
   out_375353295837387378[41] = 0;
   out_375353295837387378[42] = 0;
   out_375353295837387378[43] = 0;
   out_375353295837387378[44] = 1;
   out_375353295837387378[45] = 0;
   out_375353295837387378[46] = 0;
   out_375353295837387378[47] = 0;
   out_375353295837387378[48] = 0;
   out_375353295837387378[49] = 0;
   out_375353295837387378[50] = 0;
   out_375353295837387378[51] = 0;
   out_375353295837387378[52] = 0;
   out_375353295837387378[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_3726160678878386243) {
  err_fun(nom_x, delta_x, out_3726160678878386243);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2155180200312793477) {
  inv_err_fun(nom_x, true_x, out_2155180200312793477);
}
void pose_H_mod_fun(double *state, double *out_1509487654575086814) {
  H_mod_fun(state, out_1509487654575086814);
}
void pose_f_fun(double *state, double dt, double *out_7482202342695949568) {
  f_fun(state,  dt, out_7482202342695949568);
}
void pose_F_fun(double *state, double dt, double *out_2369821553326384413) {
  F_fun(state,  dt, out_2369821553326384413);
}
void pose_h_4(double *state, double *unused, double *out_6427218701964071028) {
  h_4(state, unused, out_6427218701964071028);
}
void pose_H_4(double *state, double *unused, double *out_4338594152176871907) {
  H_4(state, unused, out_4338594152176871907);
}
void pose_h_10(double *state, double *unused, double *out_3349948941358678945) {
  h_10(state, unused, out_3349948941358678945);
}
void pose_H_10(double *state, double *unused, double *out_5167369594330792195) {
  H_10(state, unused, out_5167369594330792195);
}
void pose_h_13(double *state, double *unused, double *out_9185091451685157654) {
  h_13(state, unused, out_9185091451685157654);
}
void pose_H_13(double *state, double *unused, double *out_1126320326844539106) {
  H_13(state, unused, out_1126320326844539106);
}
void pose_h_14(double *state, double *unused, double *out_6619584203704594921) {
  h_14(state, unused, out_6619584203704594921);
}
void pose_H_14(double *state, double *unused, double *out_375353295837387378) {
  H_14(state, unused, out_375353295837387378);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
