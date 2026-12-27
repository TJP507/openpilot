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
void err_fun(double *nom_x, double *delta_x, double *out_3049256891710112756) {
   out_3049256891710112756[0] = delta_x[0] + nom_x[0];
   out_3049256891710112756[1] = delta_x[1] + nom_x[1];
   out_3049256891710112756[2] = delta_x[2] + nom_x[2];
   out_3049256891710112756[3] = delta_x[3] + nom_x[3];
   out_3049256891710112756[4] = delta_x[4] + nom_x[4];
   out_3049256891710112756[5] = delta_x[5] + nom_x[5];
   out_3049256891710112756[6] = delta_x[6] + nom_x[6];
   out_3049256891710112756[7] = delta_x[7] + nom_x[7];
   out_3049256891710112756[8] = delta_x[8] + nom_x[8];
   out_3049256891710112756[9] = delta_x[9] + nom_x[9];
   out_3049256891710112756[10] = delta_x[10] + nom_x[10];
   out_3049256891710112756[11] = delta_x[11] + nom_x[11];
   out_3049256891710112756[12] = delta_x[12] + nom_x[12];
   out_3049256891710112756[13] = delta_x[13] + nom_x[13];
   out_3049256891710112756[14] = delta_x[14] + nom_x[14];
   out_3049256891710112756[15] = delta_x[15] + nom_x[15];
   out_3049256891710112756[16] = delta_x[16] + nom_x[16];
   out_3049256891710112756[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2540070714751537208) {
   out_2540070714751537208[0] = -nom_x[0] + true_x[0];
   out_2540070714751537208[1] = -nom_x[1] + true_x[1];
   out_2540070714751537208[2] = -nom_x[2] + true_x[2];
   out_2540070714751537208[3] = -nom_x[3] + true_x[3];
   out_2540070714751537208[4] = -nom_x[4] + true_x[4];
   out_2540070714751537208[5] = -nom_x[5] + true_x[5];
   out_2540070714751537208[6] = -nom_x[6] + true_x[6];
   out_2540070714751537208[7] = -nom_x[7] + true_x[7];
   out_2540070714751537208[8] = -nom_x[8] + true_x[8];
   out_2540070714751537208[9] = -nom_x[9] + true_x[9];
   out_2540070714751537208[10] = -nom_x[10] + true_x[10];
   out_2540070714751537208[11] = -nom_x[11] + true_x[11];
   out_2540070714751537208[12] = -nom_x[12] + true_x[12];
   out_2540070714751537208[13] = -nom_x[13] + true_x[13];
   out_2540070714751537208[14] = -nom_x[14] + true_x[14];
   out_2540070714751537208[15] = -nom_x[15] + true_x[15];
   out_2540070714751537208[16] = -nom_x[16] + true_x[16];
   out_2540070714751537208[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_9052615993279894196) {
   out_9052615993279894196[0] = 1.0;
   out_9052615993279894196[1] = 0.0;
   out_9052615993279894196[2] = 0.0;
   out_9052615993279894196[3] = 0.0;
   out_9052615993279894196[4] = 0.0;
   out_9052615993279894196[5] = 0.0;
   out_9052615993279894196[6] = 0.0;
   out_9052615993279894196[7] = 0.0;
   out_9052615993279894196[8] = 0.0;
   out_9052615993279894196[9] = 0.0;
   out_9052615993279894196[10] = 0.0;
   out_9052615993279894196[11] = 0.0;
   out_9052615993279894196[12] = 0.0;
   out_9052615993279894196[13] = 0.0;
   out_9052615993279894196[14] = 0.0;
   out_9052615993279894196[15] = 0.0;
   out_9052615993279894196[16] = 0.0;
   out_9052615993279894196[17] = 0.0;
   out_9052615993279894196[18] = 0.0;
   out_9052615993279894196[19] = 1.0;
   out_9052615993279894196[20] = 0.0;
   out_9052615993279894196[21] = 0.0;
   out_9052615993279894196[22] = 0.0;
   out_9052615993279894196[23] = 0.0;
   out_9052615993279894196[24] = 0.0;
   out_9052615993279894196[25] = 0.0;
   out_9052615993279894196[26] = 0.0;
   out_9052615993279894196[27] = 0.0;
   out_9052615993279894196[28] = 0.0;
   out_9052615993279894196[29] = 0.0;
   out_9052615993279894196[30] = 0.0;
   out_9052615993279894196[31] = 0.0;
   out_9052615993279894196[32] = 0.0;
   out_9052615993279894196[33] = 0.0;
   out_9052615993279894196[34] = 0.0;
   out_9052615993279894196[35] = 0.0;
   out_9052615993279894196[36] = 0.0;
   out_9052615993279894196[37] = 0.0;
   out_9052615993279894196[38] = 1.0;
   out_9052615993279894196[39] = 0.0;
   out_9052615993279894196[40] = 0.0;
   out_9052615993279894196[41] = 0.0;
   out_9052615993279894196[42] = 0.0;
   out_9052615993279894196[43] = 0.0;
   out_9052615993279894196[44] = 0.0;
   out_9052615993279894196[45] = 0.0;
   out_9052615993279894196[46] = 0.0;
   out_9052615993279894196[47] = 0.0;
   out_9052615993279894196[48] = 0.0;
   out_9052615993279894196[49] = 0.0;
   out_9052615993279894196[50] = 0.0;
   out_9052615993279894196[51] = 0.0;
   out_9052615993279894196[52] = 0.0;
   out_9052615993279894196[53] = 0.0;
   out_9052615993279894196[54] = 0.0;
   out_9052615993279894196[55] = 0.0;
   out_9052615993279894196[56] = 0.0;
   out_9052615993279894196[57] = 1.0;
   out_9052615993279894196[58] = 0.0;
   out_9052615993279894196[59] = 0.0;
   out_9052615993279894196[60] = 0.0;
   out_9052615993279894196[61] = 0.0;
   out_9052615993279894196[62] = 0.0;
   out_9052615993279894196[63] = 0.0;
   out_9052615993279894196[64] = 0.0;
   out_9052615993279894196[65] = 0.0;
   out_9052615993279894196[66] = 0.0;
   out_9052615993279894196[67] = 0.0;
   out_9052615993279894196[68] = 0.0;
   out_9052615993279894196[69] = 0.0;
   out_9052615993279894196[70] = 0.0;
   out_9052615993279894196[71] = 0.0;
   out_9052615993279894196[72] = 0.0;
   out_9052615993279894196[73] = 0.0;
   out_9052615993279894196[74] = 0.0;
   out_9052615993279894196[75] = 0.0;
   out_9052615993279894196[76] = 1.0;
   out_9052615993279894196[77] = 0.0;
   out_9052615993279894196[78] = 0.0;
   out_9052615993279894196[79] = 0.0;
   out_9052615993279894196[80] = 0.0;
   out_9052615993279894196[81] = 0.0;
   out_9052615993279894196[82] = 0.0;
   out_9052615993279894196[83] = 0.0;
   out_9052615993279894196[84] = 0.0;
   out_9052615993279894196[85] = 0.0;
   out_9052615993279894196[86] = 0.0;
   out_9052615993279894196[87] = 0.0;
   out_9052615993279894196[88] = 0.0;
   out_9052615993279894196[89] = 0.0;
   out_9052615993279894196[90] = 0.0;
   out_9052615993279894196[91] = 0.0;
   out_9052615993279894196[92] = 0.0;
   out_9052615993279894196[93] = 0.0;
   out_9052615993279894196[94] = 0.0;
   out_9052615993279894196[95] = 1.0;
   out_9052615993279894196[96] = 0.0;
   out_9052615993279894196[97] = 0.0;
   out_9052615993279894196[98] = 0.0;
   out_9052615993279894196[99] = 0.0;
   out_9052615993279894196[100] = 0.0;
   out_9052615993279894196[101] = 0.0;
   out_9052615993279894196[102] = 0.0;
   out_9052615993279894196[103] = 0.0;
   out_9052615993279894196[104] = 0.0;
   out_9052615993279894196[105] = 0.0;
   out_9052615993279894196[106] = 0.0;
   out_9052615993279894196[107] = 0.0;
   out_9052615993279894196[108] = 0.0;
   out_9052615993279894196[109] = 0.0;
   out_9052615993279894196[110] = 0.0;
   out_9052615993279894196[111] = 0.0;
   out_9052615993279894196[112] = 0.0;
   out_9052615993279894196[113] = 0.0;
   out_9052615993279894196[114] = 1.0;
   out_9052615993279894196[115] = 0.0;
   out_9052615993279894196[116] = 0.0;
   out_9052615993279894196[117] = 0.0;
   out_9052615993279894196[118] = 0.0;
   out_9052615993279894196[119] = 0.0;
   out_9052615993279894196[120] = 0.0;
   out_9052615993279894196[121] = 0.0;
   out_9052615993279894196[122] = 0.0;
   out_9052615993279894196[123] = 0.0;
   out_9052615993279894196[124] = 0.0;
   out_9052615993279894196[125] = 0.0;
   out_9052615993279894196[126] = 0.0;
   out_9052615993279894196[127] = 0.0;
   out_9052615993279894196[128] = 0.0;
   out_9052615993279894196[129] = 0.0;
   out_9052615993279894196[130] = 0.0;
   out_9052615993279894196[131] = 0.0;
   out_9052615993279894196[132] = 0.0;
   out_9052615993279894196[133] = 1.0;
   out_9052615993279894196[134] = 0.0;
   out_9052615993279894196[135] = 0.0;
   out_9052615993279894196[136] = 0.0;
   out_9052615993279894196[137] = 0.0;
   out_9052615993279894196[138] = 0.0;
   out_9052615993279894196[139] = 0.0;
   out_9052615993279894196[140] = 0.0;
   out_9052615993279894196[141] = 0.0;
   out_9052615993279894196[142] = 0.0;
   out_9052615993279894196[143] = 0.0;
   out_9052615993279894196[144] = 0.0;
   out_9052615993279894196[145] = 0.0;
   out_9052615993279894196[146] = 0.0;
   out_9052615993279894196[147] = 0.0;
   out_9052615993279894196[148] = 0.0;
   out_9052615993279894196[149] = 0.0;
   out_9052615993279894196[150] = 0.0;
   out_9052615993279894196[151] = 0.0;
   out_9052615993279894196[152] = 1.0;
   out_9052615993279894196[153] = 0.0;
   out_9052615993279894196[154] = 0.0;
   out_9052615993279894196[155] = 0.0;
   out_9052615993279894196[156] = 0.0;
   out_9052615993279894196[157] = 0.0;
   out_9052615993279894196[158] = 0.0;
   out_9052615993279894196[159] = 0.0;
   out_9052615993279894196[160] = 0.0;
   out_9052615993279894196[161] = 0.0;
   out_9052615993279894196[162] = 0.0;
   out_9052615993279894196[163] = 0.0;
   out_9052615993279894196[164] = 0.0;
   out_9052615993279894196[165] = 0.0;
   out_9052615993279894196[166] = 0.0;
   out_9052615993279894196[167] = 0.0;
   out_9052615993279894196[168] = 0.0;
   out_9052615993279894196[169] = 0.0;
   out_9052615993279894196[170] = 0.0;
   out_9052615993279894196[171] = 1.0;
   out_9052615993279894196[172] = 0.0;
   out_9052615993279894196[173] = 0.0;
   out_9052615993279894196[174] = 0.0;
   out_9052615993279894196[175] = 0.0;
   out_9052615993279894196[176] = 0.0;
   out_9052615993279894196[177] = 0.0;
   out_9052615993279894196[178] = 0.0;
   out_9052615993279894196[179] = 0.0;
   out_9052615993279894196[180] = 0.0;
   out_9052615993279894196[181] = 0.0;
   out_9052615993279894196[182] = 0.0;
   out_9052615993279894196[183] = 0.0;
   out_9052615993279894196[184] = 0.0;
   out_9052615993279894196[185] = 0.0;
   out_9052615993279894196[186] = 0.0;
   out_9052615993279894196[187] = 0.0;
   out_9052615993279894196[188] = 0.0;
   out_9052615993279894196[189] = 0.0;
   out_9052615993279894196[190] = 1.0;
   out_9052615993279894196[191] = 0.0;
   out_9052615993279894196[192] = 0.0;
   out_9052615993279894196[193] = 0.0;
   out_9052615993279894196[194] = 0.0;
   out_9052615993279894196[195] = 0.0;
   out_9052615993279894196[196] = 0.0;
   out_9052615993279894196[197] = 0.0;
   out_9052615993279894196[198] = 0.0;
   out_9052615993279894196[199] = 0.0;
   out_9052615993279894196[200] = 0.0;
   out_9052615993279894196[201] = 0.0;
   out_9052615993279894196[202] = 0.0;
   out_9052615993279894196[203] = 0.0;
   out_9052615993279894196[204] = 0.0;
   out_9052615993279894196[205] = 0.0;
   out_9052615993279894196[206] = 0.0;
   out_9052615993279894196[207] = 0.0;
   out_9052615993279894196[208] = 0.0;
   out_9052615993279894196[209] = 1.0;
   out_9052615993279894196[210] = 0.0;
   out_9052615993279894196[211] = 0.0;
   out_9052615993279894196[212] = 0.0;
   out_9052615993279894196[213] = 0.0;
   out_9052615993279894196[214] = 0.0;
   out_9052615993279894196[215] = 0.0;
   out_9052615993279894196[216] = 0.0;
   out_9052615993279894196[217] = 0.0;
   out_9052615993279894196[218] = 0.0;
   out_9052615993279894196[219] = 0.0;
   out_9052615993279894196[220] = 0.0;
   out_9052615993279894196[221] = 0.0;
   out_9052615993279894196[222] = 0.0;
   out_9052615993279894196[223] = 0.0;
   out_9052615993279894196[224] = 0.0;
   out_9052615993279894196[225] = 0.0;
   out_9052615993279894196[226] = 0.0;
   out_9052615993279894196[227] = 0.0;
   out_9052615993279894196[228] = 1.0;
   out_9052615993279894196[229] = 0.0;
   out_9052615993279894196[230] = 0.0;
   out_9052615993279894196[231] = 0.0;
   out_9052615993279894196[232] = 0.0;
   out_9052615993279894196[233] = 0.0;
   out_9052615993279894196[234] = 0.0;
   out_9052615993279894196[235] = 0.0;
   out_9052615993279894196[236] = 0.0;
   out_9052615993279894196[237] = 0.0;
   out_9052615993279894196[238] = 0.0;
   out_9052615993279894196[239] = 0.0;
   out_9052615993279894196[240] = 0.0;
   out_9052615993279894196[241] = 0.0;
   out_9052615993279894196[242] = 0.0;
   out_9052615993279894196[243] = 0.0;
   out_9052615993279894196[244] = 0.0;
   out_9052615993279894196[245] = 0.0;
   out_9052615993279894196[246] = 0.0;
   out_9052615993279894196[247] = 1.0;
   out_9052615993279894196[248] = 0.0;
   out_9052615993279894196[249] = 0.0;
   out_9052615993279894196[250] = 0.0;
   out_9052615993279894196[251] = 0.0;
   out_9052615993279894196[252] = 0.0;
   out_9052615993279894196[253] = 0.0;
   out_9052615993279894196[254] = 0.0;
   out_9052615993279894196[255] = 0.0;
   out_9052615993279894196[256] = 0.0;
   out_9052615993279894196[257] = 0.0;
   out_9052615993279894196[258] = 0.0;
   out_9052615993279894196[259] = 0.0;
   out_9052615993279894196[260] = 0.0;
   out_9052615993279894196[261] = 0.0;
   out_9052615993279894196[262] = 0.0;
   out_9052615993279894196[263] = 0.0;
   out_9052615993279894196[264] = 0.0;
   out_9052615993279894196[265] = 0.0;
   out_9052615993279894196[266] = 1.0;
   out_9052615993279894196[267] = 0.0;
   out_9052615993279894196[268] = 0.0;
   out_9052615993279894196[269] = 0.0;
   out_9052615993279894196[270] = 0.0;
   out_9052615993279894196[271] = 0.0;
   out_9052615993279894196[272] = 0.0;
   out_9052615993279894196[273] = 0.0;
   out_9052615993279894196[274] = 0.0;
   out_9052615993279894196[275] = 0.0;
   out_9052615993279894196[276] = 0.0;
   out_9052615993279894196[277] = 0.0;
   out_9052615993279894196[278] = 0.0;
   out_9052615993279894196[279] = 0.0;
   out_9052615993279894196[280] = 0.0;
   out_9052615993279894196[281] = 0.0;
   out_9052615993279894196[282] = 0.0;
   out_9052615993279894196[283] = 0.0;
   out_9052615993279894196[284] = 0.0;
   out_9052615993279894196[285] = 1.0;
   out_9052615993279894196[286] = 0.0;
   out_9052615993279894196[287] = 0.0;
   out_9052615993279894196[288] = 0.0;
   out_9052615993279894196[289] = 0.0;
   out_9052615993279894196[290] = 0.0;
   out_9052615993279894196[291] = 0.0;
   out_9052615993279894196[292] = 0.0;
   out_9052615993279894196[293] = 0.0;
   out_9052615993279894196[294] = 0.0;
   out_9052615993279894196[295] = 0.0;
   out_9052615993279894196[296] = 0.0;
   out_9052615993279894196[297] = 0.0;
   out_9052615993279894196[298] = 0.0;
   out_9052615993279894196[299] = 0.0;
   out_9052615993279894196[300] = 0.0;
   out_9052615993279894196[301] = 0.0;
   out_9052615993279894196[302] = 0.0;
   out_9052615993279894196[303] = 0.0;
   out_9052615993279894196[304] = 1.0;
   out_9052615993279894196[305] = 0.0;
   out_9052615993279894196[306] = 0.0;
   out_9052615993279894196[307] = 0.0;
   out_9052615993279894196[308] = 0.0;
   out_9052615993279894196[309] = 0.0;
   out_9052615993279894196[310] = 0.0;
   out_9052615993279894196[311] = 0.0;
   out_9052615993279894196[312] = 0.0;
   out_9052615993279894196[313] = 0.0;
   out_9052615993279894196[314] = 0.0;
   out_9052615993279894196[315] = 0.0;
   out_9052615993279894196[316] = 0.0;
   out_9052615993279894196[317] = 0.0;
   out_9052615993279894196[318] = 0.0;
   out_9052615993279894196[319] = 0.0;
   out_9052615993279894196[320] = 0.0;
   out_9052615993279894196[321] = 0.0;
   out_9052615993279894196[322] = 0.0;
   out_9052615993279894196[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5977542051548346994) {
   out_5977542051548346994[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5977542051548346994[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5977542051548346994[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5977542051548346994[3] = dt*state[12] + state[3];
   out_5977542051548346994[4] = dt*state[13] + state[4];
   out_5977542051548346994[5] = dt*state[14] + state[5];
   out_5977542051548346994[6] = state[6];
   out_5977542051548346994[7] = state[7];
   out_5977542051548346994[8] = state[8];
   out_5977542051548346994[9] = state[9];
   out_5977542051548346994[10] = state[10];
   out_5977542051548346994[11] = state[11];
   out_5977542051548346994[12] = state[12];
   out_5977542051548346994[13] = state[13];
   out_5977542051548346994[14] = state[14];
   out_5977542051548346994[15] = state[15];
   out_5977542051548346994[16] = state[16];
   out_5977542051548346994[17] = state[17];
}
void F_fun(double *state, double dt, double *out_288140189684916350) {
   out_288140189684916350[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_288140189684916350[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_288140189684916350[2] = 0;
   out_288140189684916350[3] = 0;
   out_288140189684916350[4] = 0;
   out_288140189684916350[5] = 0;
   out_288140189684916350[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_288140189684916350[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_288140189684916350[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_288140189684916350[9] = 0;
   out_288140189684916350[10] = 0;
   out_288140189684916350[11] = 0;
   out_288140189684916350[12] = 0;
   out_288140189684916350[13] = 0;
   out_288140189684916350[14] = 0;
   out_288140189684916350[15] = 0;
   out_288140189684916350[16] = 0;
   out_288140189684916350[17] = 0;
   out_288140189684916350[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_288140189684916350[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_288140189684916350[20] = 0;
   out_288140189684916350[21] = 0;
   out_288140189684916350[22] = 0;
   out_288140189684916350[23] = 0;
   out_288140189684916350[24] = 0;
   out_288140189684916350[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_288140189684916350[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_288140189684916350[27] = 0;
   out_288140189684916350[28] = 0;
   out_288140189684916350[29] = 0;
   out_288140189684916350[30] = 0;
   out_288140189684916350[31] = 0;
   out_288140189684916350[32] = 0;
   out_288140189684916350[33] = 0;
   out_288140189684916350[34] = 0;
   out_288140189684916350[35] = 0;
   out_288140189684916350[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_288140189684916350[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_288140189684916350[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_288140189684916350[39] = 0;
   out_288140189684916350[40] = 0;
   out_288140189684916350[41] = 0;
   out_288140189684916350[42] = 0;
   out_288140189684916350[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_288140189684916350[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_288140189684916350[45] = 0;
   out_288140189684916350[46] = 0;
   out_288140189684916350[47] = 0;
   out_288140189684916350[48] = 0;
   out_288140189684916350[49] = 0;
   out_288140189684916350[50] = 0;
   out_288140189684916350[51] = 0;
   out_288140189684916350[52] = 0;
   out_288140189684916350[53] = 0;
   out_288140189684916350[54] = 0;
   out_288140189684916350[55] = 0;
   out_288140189684916350[56] = 0;
   out_288140189684916350[57] = 1;
   out_288140189684916350[58] = 0;
   out_288140189684916350[59] = 0;
   out_288140189684916350[60] = 0;
   out_288140189684916350[61] = 0;
   out_288140189684916350[62] = 0;
   out_288140189684916350[63] = 0;
   out_288140189684916350[64] = 0;
   out_288140189684916350[65] = 0;
   out_288140189684916350[66] = dt;
   out_288140189684916350[67] = 0;
   out_288140189684916350[68] = 0;
   out_288140189684916350[69] = 0;
   out_288140189684916350[70] = 0;
   out_288140189684916350[71] = 0;
   out_288140189684916350[72] = 0;
   out_288140189684916350[73] = 0;
   out_288140189684916350[74] = 0;
   out_288140189684916350[75] = 0;
   out_288140189684916350[76] = 1;
   out_288140189684916350[77] = 0;
   out_288140189684916350[78] = 0;
   out_288140189684916350[79] = 0;
   out_288140189684916350[80] = 0;
   out_288140189684916350[81] = 0;
   out_288140189684916350[82] = 0;
   out_288140189684916350[83] = 0;
   out_288140189684916350[84] = 0;
   out_288140189684916350[85] = dt;
   out_288140189684916350[86] = 0;
   out_288140189684916350[87] = 0;
   out_288140189684916350[88] = 0;
   out_288140189684916350[89] = 0;
   out_288140189684916350[90] = 0;
   out_288140189684916350[91] = 0;
   out_288140189684916350[92] = 0;
   out_288140189684916350[93] = 0;
   out_288140189684916350[94] = 0;
   out_288140189684916350[95] = 1;
   out_288140189684916350[96] = 0;
   out_288140189684916350[97] = 0;
   out_288140189684916350[98] = 0;
   out_288140189684916350[99] = 0;
   out_288140189684916350[100] = 0;
   out_288140189684916350[101] = 0;
   out_288140189684916350[102] = 0;
   out_288140189684916350[103] = 0;
   out_288140189684916350[104] = dt;
   out_288140189684916350[105] = 0;
   out_288140189684916350[106] = 0;
   out_288140189684916350[107] = 0;
   out_288140189684916350[108] = 0;
   out_288140189684916350[109] = 0;
   out_288140189684916350[110] = 0;
   out_288140189684916350[111] = 0;
   out_288140189684916350[112] = 0;
   out_288140189684916350[113] = 0;
   out_288140189684916350[114] = 1;
   out_288140189684916350[115] = 0;
   out_288140189684916350[116] = 0;
   out_288140189684916350[117] = 0;
   out_288140189684916350[118] = 0;
   out_288140189684916350[119] = 0;
   out_288140189684916350[120] = 0;
   out_288140189684916350[121] = 0;
   out_288140189684916350[122] = 0;
   out_288140189684916350[123] = 0;
   out_288140189684916350[124] = 0;
   out_288140189684916350[125] = 0;
   out_288140189684916350[126] = 0;
   out_288140189684916350[127] = 0;
   out_288140189684916350[128] = 0;
   out_288140189684916350[129] = 0;
   out_288140189684916350[130] = 0;
   out_288140189684916350[131] = 0;
   out_288140189684916350[132] = 0;
   out_288140189684916350[133] = 1;
   out_288140189684916350[134] = 0;
   out_288140189684916350[135] = 0;
   out_288140189684916350[136] = 0;
   out_288140189684916350[137] = 0;
   out_288140189684916350[138] = 0;
   out_288140189684916350[139] = 0;
   out_288140189684916350[140] = 0;
   out_288140189684916350[141] = 0;
   out_288140189684916350[142] = 0;
   out_288140189684916350[143] = 0;
   out_288140189684916350[144] = 0;
   out_288140189684916350[145] = 0;
   out_288140189684916350[146] = 0;
   out_288140189684916350[147] = 0;
   out_288140189684916350[148] = 0;
   out_288140189684916350[149] = 0;
   out_288140189684916350[150] = 0;
   out_288140189684916350[151] = 0;
   out_288140189684916350[152] = 1;
   out_288140189684916350[153] = 0;
   out_288140189684916350[154] = 0;
   out_288140189684916350[155] = 0;
   out_288140189684916350[156] = 0;
   out_288140189684916350[157] = 0;
   out_288140189684916350[158] = 0;
   out_288140189684916350[159] = 0;
   out_288140189684916350[160] = 0;
   out_288140189684916350[161] = 0;
   out_288140189684916350[162] = 0;
   out_288140189684916350[163] = 0;
   out_288140189684916350[164] = 0;
   out_288140189684916350[165] = 0;
   out_288140189684916350[166] = 0;
   out_288140189684916350[167] = 0;
   out_288140189684916350[168] = 0;
   out_288140189684916350[169] = 0;
   out_288140189684916350[170] = 0;
   out_288140189684916350[171] = 1;
   out_288140189684916350[172] = 0;
   out_288140189684916350[173] = 0;
   out_288140189684916350[174] = 0;
   out_288140189684916350[175] = 0;
   out_288140189684916350[176] = 0;
   out_288140189684916350[177] = 0;
   out_288140189684916350[178] = 0;
   out_288140189684916350[179] = 0;
   out_288140189684916350[180] = 0;
   out_288140189684916350[181] = 0;
   out_288140189684916350[182] = 0;
   out_288140189684916350[183] = 0;
   out_288140189684916350[184] = 0;
   out_288140189684916350[185] = 0;
   out_288140189684916350[186] = 0;
   out_288140189684916350[187] = 0;
   out_288140189684916350[188] = 0;
   out_288140189684916350[189] = 0;
   out_288140189684916350[190] = 1;
   out_288140189684916350[191] = 0;
   out_288140189684916350[192] = 0;
   out_288140189684916350[193] = 0;
   out_288140189684916350[194] = 0;
   out_288140189684916350[195] = 0;
   out_288140189684916350[196] = 0;
   out_288140189684916350[197] = 0;
   out_288140189684916350[198] = 0;
   out_288140189684916350[199] = 0;
   out_288140189684916350[200] = 0;
   out_288140189684916350[201] = 0;
   out_288140189684916350[202] = 0;
   out_288140189684916350[203] = 0;
   out_288140189684916350[204] = 0;
   out_288140189684916350[205] = 0;
   out_288140189684916350[206] = 0;
   out_288140189684916350[207] = 0;
   out_288140189684916350[208] = 0;
   out_288140189684916350[209] = 1;
   out_288140189684916350[210] = 0;
   out_288140189684916350[211] = 0;
   out_288140189684916350[212] = 0;
   out_288140189684916350[213] = 0;
   out_288140189684916350[214] = 0;
   out_288140189684916350[215] = 0;
   out_288140189684916350[216] = 0;
   out_288140189684916350[217] = 0;
   out_288140189684916350[218] = 0;
   out_288140189684916350[219] = 0;
   out_288140189684916350[220] = 0;
   out_288140189684916350[221] = 0;
   out_288140189684916350[222] = 0;
   out_288140189684916350[223] = 0;
   out_288140189684916350[224] = 0;
   out_288140189684916350[225] = 0;
   out_288140189684916350[226] = 0;
   out_288140189684916350[227] = 0;
   out_288140189684916350[228] = 1;
   out_288140189684916350[229] = 0;
   out_288140189684916350[230] = 0;
   out_288140189684916350[231] = 0;
   out_288140189684916350[232] = 0;
   out_288140189684916350[233] = 0;
   out_288140189684916350[234] = 0;
   out_288140189684916350[235] = 0;
   out_288140189684916350[236] = 0;
   out_288140189684916350[237] = 0;
   out_288140189684916350[238] = 0;
   out_288140189684916350[239] = 0;
   out_288140189684916350[240] = 0;
   out_288140189684916350[241] = 0;
   out_288140189684916350[242] = 0;
   out_288140189684916350[243] = 0;
   out_288140189684916350[244] = 0;
   out_288140189684916350[245] = 0;
   out_288140189684916350[246] = 0;
   out_288140189684916350[247] = 1;
   out_288140189684916350[248] = 0;
   out_288140189684916350[249] = 0;
   out_288140189684916350[250] = 0;
   out_288140189684916350[251] = 0;
   out_288140189684916350[252] = 0;
   out_288140189684916350[253] = 0;
   out_288140189684916350[254] = 0;
   out_288140189684916350[255] = 0;
   out_288140189684916350[256] = 0;
   out_288140189684916350[257] = 0;
   out_288140189684916350[258] = 0;
   out_288140189684916350[259] = 0;
   out_288140189684916350[260] = 0;
   out_288140189684916350[261] = 0;
   out_288140189684916350[262] = 0;
   out_288140189684916350[263] = 0;
   out_288140189684916350[264] = 0;
   out_288140189684916350[265] = 0;
   out_288140189684916350[266] = 1;
   out_288140189684916350[267] = 0;
   out_288140189684916350[268] = 0;
   out_288140189684916350[269] = 0;
   out_288140189684916350[270] = 0;
   out_288140189684916350[271] = 0;
   out_288140189684916350[272] = 0;
   out_288140189684916350[273] = 0;
   out_288140189684916350[274] = 0;
   out_288140189684916350[275] = 0;
   out_288140189684916350[276] = 0;
   out_288140189684916350[277] = 0;
   out_288140189684916350[278] = 0;
   out_288140189684916350[279] = 0;
   out_288140189684916350[280] = 0;
   out_288140189684916350[281] = 0;
   out_288140189684916350[282] = 0;
   out_288140189684916350[283] = 0;
   out_288140189684916350[284] = 0;
   out_288140189684916350[285] = 1;
   out_288140189684916350[286] = 0;
   out_288140189684916350[287] = 0;
   out_288140189684916350[288] = 0;
   out_288140189684916350[289] = 0;
   out_288140189684916350[290] = 0;
   out_288140189684916350[291] = 0;
   out_288140189684916350[292] = 0;
   out_288140189684916350[293] = 0;
   out_288140189684916350[294] = 0;
   out_288140189684916350[295] = 0;
   out_288140189684916350[296] = 0;
   out_288140189684916350[297] = 0;
   out_288140189684916350[298] = 0;
   out_288140189684916350[299] = 0;
   out_288140189684916350[300] = 0;
   out_288140189684916350[301] = 0;
   out_288140189684916350[302] = 0;
   out_288140189684916350[303] = 0;
   out_288140189684916350[304] = 1;
   out_288140189684916350[305] = 0;
   out_288140189684916350[306] = 0;
   out_288140189684916350[307] = 0;
   out_288140189684916350[308] = 0;
   out_288140189684916350[309] = 0;
   out_288140189684916350[310] = 0;
   out_288140189684916350[311] = 0;
   out_288140189684916350[312] = 0;
   out_288140189684916350[313] = 0;
   out_288140189684916350[314] = 0;
   out_288140189684916350[315] = 0;
   out_288140189684916350[316] = 0;
   out_288140189684916350[317] = 0;
   out_288140189684916350[318] = 0;
   out_288140189684916350[319] = 0;
   out_288140189684916350[320] = 0;
   out_288140189684916350[321] = 0;
   out_288140189684916350[322] = 0;
   out_288140189684916350[323] = 1;
}
void h_4(double *state, double *unused, double *out_6947647335334185937) {
   out_6947647335334185937[0] = state[6] + state[9];
   out_6947647335334185937[1] = state[7] + state[10];
   out_6947647335334185937[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4437988956350577832) {
   out_4437988956350577832[0] = 0;
   out_4437988956350577832[1] = 0;
   out_4437988956350577832[2] = 0;
   out_4437988956350577832[3] = 0;
   out_4437988956350577832[4] = 0;
   out_4437988956350577832[5] = 0;
   out_4437988956350577832[6] = 1;
   out_4437988956350577832[7] = 0;
   out_4437988956350577832[8] = 0;
   out_4437988956350577832[9] = 1;
   out_4437988956350577832[10] = 0;
   out_4437988956350577832[11] = 0;
   out_4437988956350577832[12] = 0;
   out_4437988956350577832[13] = 0;
   out_4437988956350577832[14] = 0;
   out_4437988956350577832[15] = 0;
   out_4437988956350577832[16] = 0;
   out_4437988956350577832[17] = 0;
   out_4437988956350577832[18] = 0;
   out_4437988956350577832[19] = 0;
   out_4437988956350577832[20] = 0;
   out_4437988956350577832[21] = 0;
   out_4437988956350577832[22] = 0;
   out_4437988956350577832[23] = 0;
   out_4437988956350577832[24] = 0;
   out_4437988956350577832[25] = 1;
   out_4437988956350577832[26] = 0;
   out_4437988956350577832[27] = 0;
   out_4437988956350577832[28] = 1;
   out_4437988956350577832[29] = 0;
   out_4437988956350577832[30] = 0;
   out_4437988956350577832[31] = 0;
   out_4437988956350577832[32] = 0;
   out_4437988956350577832[33] = 0;
   out_4437988956350577832[34] = 0;
   out_4437988956350577832[35] = 0;
   out_4437988956350577832[36] = 0;
   out_4437988956350577832[37] = 0;
   out_4437988956350577832[38] = 0;
   out_4437988956350577832[39] = 0;
   out_4437988956350577832[40] = 0;
   out_4437988956350577832[41] = 0;
   out_4437988956350577832[42] = 0;
   out_4437988956350577832[43] = 0;
   out_4437988956350577832[44] = 1;
   out_4437988956350577832[45] = 0;
   out_4437988956350577832[46] = 0;
   out_4437988956350577832[47] = 1;
   out_4437988956350577832[48] = 0;
   out_4437988956350577832[49] = 0;
   out_4437988956350577832[50] = 0;
   out_4437988956350577832[51] = 0;
   out_4437988956350577832[52] = 0;
   out_4437988956350577832[53] = 0;
}
void h_10(double *state, double *unused, double *out_7304096122222776646) {
   out_7304096122222776646[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7304096122222776646[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7304096122222776646[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8972430114254193983) {
   out_8972430114254193983[0] = 0;
   out_8972430114254193983[1] = 9.8100000000000005*cos(state[1]);
   out_8972430114254193983[2] = 0;
   out_8972430114254193983[3] = 0;
   out_8972430114254193983[4] = -state[8];
   out_8972430114254193983[5] = state[7];
   out_8972430114254193983[6] = 0;
   out_8972430114254193983[7] = state[5];
   out_8972430114254193983[8] = -state[4];
   out_8972430114254193983[9] = 0;
   out_8972430114254193983[10] = 0;
   out_8972430114254193983[11] = 0;
   out_8972430114254193983[12] = 1;
   out_8972430114254193983[13] = 0;
   out_8972430114254193983[14] = 0;
   out_8972430114254193983[15] = 1;
   out_8972430114254193983[16] = 0;
   out_8972430114254193983[17] = 0;
   out_8972430114254193983[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8972430114254193983[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8972430114254193983[20] = 0;
   out_8972430114254193983[21] = state[8];
   out_8972430114254193983[22] = 0;
   out_8972430114254193983[23] = -state[6];
   out_8972430114254193983[24] = -state[5];
   out_8972430114254193983[25] = 0;
   out_8972430114254193983[26] = state[3];
   out_8972430114254193983[27] = 0;
   out_8972430114254193983[28] = 0;
   out_8972430114254193983[29] = 0;
   out_8972430114254193983[30] = 0;
   out_8972430114254193983[31] = 1;
   out_8972430114254193983[32] = 0;
   out_8972430114254193983[33] = 0;
   out_8972430114254193983[34] = 1;
   out_8972430114254193983[35] = 0;
   out_8972430114254193983[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8972430114254193983[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8972430114254193983[38] = 0;
   out_8972430114254193983[39] = -state[7];
   out_8972430114254193983[40] = state[6];
   out_8972430114254193983[41] = 0;
   out_8972430114254193983[42] = state[4];
   out_8972430114254193983[43] = -state[3];
   out_8972430114254193983[44] = 0;
   out_8972430114254193983[45] = 0;
   out_8972430114254193983[46] = 0;
   out_8972430114254193983[47] = 0;
   out_8972430114254193983[48] = 0;
   out_8972430114254193983[49] = 0;
   out_8972430114254193983[50] = 1;
   out_8972430114254193983[51] = 0;
   out_8972430114254193983[52] = 0;
   out_8972430114254193983[53] = 1;
}
void h_13(double *state, double *unused, double *out_4815571951708478959) {
   out_4815571951708478959[0] = state[3];
   out_4815571951708478959[1] = state[4];
   out_4815571951708478959[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3172642251966123097) {
   out_3172642251966123097[0] = 0;
   out_3172642251966123097[1] = 0;
   out_3172642251966123097[2] = 0;
   out_3172642251966123097[3] = 1;
   out_3172642251966123097[4] = 0;
   out_3172642251966123097[5] = 0;
   out_3172642251966123097[6] = 0;
   out_3172642251966123097[7] = 0;
   out_3172642251966123097[8] = 0;
   out_3172642251966123097[9] = 0;
   out_3172642251966123097[10] = 0;
   out_3172642251966123097[11] = 0;
   out_3172642251966123097[12] = 0;
   out_3172642251966123097[13] = 0;
   out_3172642251966123097[14] = 0;
   out_3172642251966123097[15] = 0;
   out_3172642251966123097[16] = 0;
   out_3172642251966123097[17] = 0;
   out_3172642251966123097[18] = 0;
   out_3172642251966123097[19] = 0;
   out_3172642251966123097[20] = 0;
   out_3172642251966123097[21] = 0;
   out_3172642251966123097[22] = 1;
   out_3172642251966123097[23] = 0;
   out_3172642251966123097[24] = 0;
   out_3172642251966123097[25] = 0;
   out_3172642251966123097[26] = 0;
   out_3172642251966123097[27] = 0;
   out_3172642251966123097[28] = 0;
   out_3172642251966123097[29] = 0;
   out_3172642251966123097[30] = 0;
   out_3172642251966123097[31] = 0;
   out_3172642251966123097[32] = 0;
   out_3172642251966123097[33] = 0;
   out_3172642251966123097[34] = 0;
   out_3172642251966123097[35] = 0;
   out_3172642251966123097[36] = 0;
   out_3172642251966123097[37] = 0;
   out_3172642251966123097[38] = 0;
   out_3172642251966123097[39] = 0;
   out_3172642251966123097[40] = 0;
   out_3172642251966123097[41] = 1;
   out_3172642251966123097[42] = 0;
   out_3172642251966123097[43] = 0;
   out_3172642251966123097[44] = 0;
   out_3172642251966123097[45] = 0;
   out_3172642251966123097[46] = 0;
   out_3172642251966123097[47] = 0;
   out_3172642251966123097[48] = 0;
   out_3172642251966123097[49] = 0;
   out_3172642251966123097[50] = 0;
   out_3172642251966123097[51] = 0;
   out_3172642251966123097[52] = 0;
   out_3172642251966123097[53] = 0;
}
void h_14(double *state, double *unused, double *out_5967676110710920117) {
   out_5967676110710920117[0] = state[6];
   out_5967676110710920117[1] = state[7];
   out_5967676110710920117[2] = state[8];
}
void H_14(double *state, double *unused, double *out_474748100011093303) {
   out_474748100011093303[0] = 0;
   out_474748100011093303[1] = 0;
   out_474748100011093303[2] = 0;
   out_474748100011093303[3] = 0;
   out_474748100011093303[4] = 0;
   out_474748100011093303[5] = 0;
   out_474748100011093303[6] = 1;
   out_474748100011093303[7] = 0;
   out_474748100011093303[8] = 0;
   out_474748100011093303[9] = 0;
   out_474748100011093303[10] = 0;
   out_474748100011093303[11] = 0;
   out_474748100011093303[12] = 0;
   out_474748100011093303[13] = 0;
   out_474748100011093303[14] = 0;
   out_474748100011093303[15] = 0;
   out_474748100011093303[16] = 0;
   out_474748100011093303[17] = 0;
   out_474748100011093303[18] = 0;
   out_474748100011093303[19] = 0;
   out_474748100011093303[20] = 0;
   out_474748100011093303[21] = 0;
   out_474748100011093303[22] = 0;
   out_474748100011093303[23] = 0;
   out_474748100011093303[24] = 0;
   out_474748100011093303[25] = 1;
   out_474748100011093303[26] = 0;
   out_474748100011093303[27] = 0;
   out_474748100011093303[28] = 0;
   out_474748100011093303[29] = 0;
   out_474748100011093303[30] = 0;
   out_474748100011093303[31] = 0;
   out_474748100011093303[32] = 0;
   out_474748100011093303[33] = 0;
   out_474748100011093303[34] = 0;
   out_474748100011093303[35] = 0;
   out_474748100011093303[36] = 0;
   out_474748100011093303[37] = 0;
   out_474748100011093303[38] = 0;
   out_474748100011093303[39] = 0;
   out_474748100011093303[40] = 0;
   out_474748100011093303[41] = 0;
   out_474748100011093303[42] = 0;
   out_474748100011093303[43] = 0;
   out_474748100011093303[44] = 1;
   out_474748100011093303[45] = 0;
   out_474748100011093303[46] = 0;
   out_474748100011093303[47] = 0;
   out_474748100011093303[48] = 0;
   out_474748100011093303[49] = 0;
   out_474748100011093303[50] = 0;
   out_474748100011093303[51] = 0;
   out_474748100011093303[52] = 0;
   out_474748100011093303[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3049256891710112756) {
  err_fun(nom_x, delta_x, out_3049256891710112756);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2540070714751537208) {
  inv_err_fun(nom_x, true_x, out_2540070714751537208);
}
void pose_H_mod_fun(double *state, double *out_9052615993279894196) {
  H_mod_fun(state, out_9052615993279894196);
}
void pose_f_fun(double *state, double dt, double *out_5977542051548346994) {
  f_fun(state,  dt, out_5977542051548346994);
}
void pose_F_fun(double *state, double dt, double *out_288140189684916350) {
  F_fun(state,  dt, out_288140189684916350);
}
void pose_h_4(double *state, double *unused, double *out_6947647335334185937) {
  h_4(state, unused, out_6947647335334185937);
}
void pose_H_4(double *state, double *unused, double *out_4437988956350577832) {
  H_4(state, unused, out_4437988956350577832);
}
void pose_h_10(double *state, double *unused, double *out_7304096122222776646) {
  h_10(state, unused, out_7304096122222776646);
}
void pose_H_10(double *state, double *unused, double *out_8972430114254193983) {
  H_10(state, unused, out_8972430114254193983);
}
void pose_h_13(double *state, double *unused, double *out_4815571951708478959) {
  h_13(state, unused, out_4815571951708478959);
}
void pose_H_13(double *state, double *unused, double *out_3172642251966123097) {
  H_13(state, unused, out_3172642251966123097);
}
void pose_h_14(double *state, double *unused, double *out_5967676110710920117) {
  h_14(state, unused, out_5967676110710920117);
}
void pose_H_14(double *state, double *unused, double *out_474748100011093303) {
  H_14(state, unused, out_474748100011093303);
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
