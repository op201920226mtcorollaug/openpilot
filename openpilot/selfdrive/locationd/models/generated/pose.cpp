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
void err_fun(double *nom_x, double *delta_x, double *out_8990574607104002948) {
   out_8990574607104002948[0] = delta_x[0] + nom_x[0];
   out_8990574607104002948[1] = delta_x[1] + nom_x[1];
   out_8990574607104002948[2] = delta_x[2] + nom_x[2];
   out_8990574607104002948[3] = delta_x[3] + nom_x[3];
   out_8990574607104002948[4] = delta_x[4] + nom_x[4];
   out_8990574607104002948[5] = delta_x[5] + nom_x[5];
   out_8990574607104002948[6] = delta_x[6] + nom_x[6];
   out_8990574607104002948[7] = delta_x[7] + nom_x[7];
   out_8990574607104002948[8] = delta_x[8] + nom_x[8];
   out_8990574607104002948[9] = delta_x[9] + nom_x[9];
   out_8990574607104002948[10] = delta_x[10] + nom_x[10];
   out_8990574607104002948[11] = delta_x[11] + nom_x[11];
   out_8990574607104002948[12] = delta_x[12] + nom_x[12];
   out_8990574607104002948[13] = delta_x[13] + nom_x[13];
   out_8990574607104002948[14] = delta_x[14] + nom_x[14];
   out_8990574607104002948[15] = delta_x[15] + nom_x[15];
   out_8990574607104002948[16] = delta_x[16] + nom_x[16];
   out_8990574607104002948[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2538837772411471979) {
   out_2538837772411471979[0] = -nom_x[0] + true_x[0];
   out_2538837772411471979[1] = -nom_x[1] + true_x[1];
   out_2538837772411471979[2] = -nom_x[2] + true_x[2];
   out_2538837772411471979[3] = -nom_x[3] + true_x[3];
   out_2538837772411471979[4] = -nom_x[4] + true_x[4];
   out_2538837772411471979[5] = -nom_x[5] + true_x[5];
   out_2538837772411471979[6] = -nom_x[6] + true_x[6];
   out_2538837772411471979[7] = -nom_x[7] + true_x[7];
   out_2538837772411471979[8] = -nom_x[8] + true_x[8];
   out_2538837772411471979[9] = -nom_x[9] + true_x[9];
   out_2538837772411471979[10] = -nom_x[10] + true_x[10];
   out_2538837772411471979[11] = -nom_x[11] + true_x[11];
   out_2538837772411471979[12] = -nom_x[12] + true_x[12];
   out_2538837772411471979[13] = -nom_x[13] + true_x[13];
   out_2538837772411471979[14] = -nom_x[14] + true_x[14];
   out_2538837772411471979[15] = -nom_x[15] + true_x[15];
   out_2538837772411471979[16] = -nom_x[16] + true_x[16];
   out_2538837772411471979[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8462445713041496375) {
   out_8462445713041496375[0] = 1.0;
   out_8462445713041496375[1] = 0.0;
   out_8462445713041496375[2] = 0.0;
   out_8462445713041496375[3] = 0.0;
   out_8462445713041496375[4] = 0.0;
   out_8462445713041496375[5] = 0.0;
   out_8462445713041496375[6] = 0.0;
   out_8462445713041496375[7] = 0.0;
   out_8462445713041496375[8] = 0.0;
   out_8462445713041496375[9] = 0.0;
   out_8462445713041496375[10] = 0.0;
   out_8462445713041496375[11] = 0.0;
   out_8462445713041496375[12] = 0.0;
   out_8462445713041496375[13] = 0.0;
   out_8462445713041496375[14] = 0.0;
   out_8462445713041496375[15] = 0.0;
   out_8462445713041496375[16] = 0.0;
   out_8462445713041496375[17] = 0.0;
   out_8462445713041496375[18] = 0.0;
   out_8462445713041496375[19] = 1.0;
   out_8462445713041496375[20] = 0.0;
   out_8462445713041496375[21] = 0.0;
   out_8462445713041496375[22] = 0.0;
   out_8462445713041496375[23] = 0.0;
   out_8462445713041496375[24] = 0.0;
   out_8462445713041496375[25] = 0.0;
   out_8462445713041496375[26] = 0.0;
   out_8462445713041496375[27] = 0.0;
   out_8462445713041496375[28] = 0.0;
   out_8462445713041496375[29] = 0.0;
   out_8462445713041496375[30] = 0.0;
   out_8462445713041496375[31] = 0.0;
   out_8462445713041496375[32] = 0.0;
   out_8462445713041496375[33] = 0.0;
   out_8462445713041496375[34] = 0.0;
   out_8462445713041496375[35] = 0.0;
   out_8462445713041496375[36] = 0.0;
   out_8462445713041496375[37] = 0.0;
   out_8462445713041496375[38] = 1.0;
   out_8462445713041496375[39] = 0.0;
   out_8462445713041496375[40] = 0.0;
   out_8462445713041496375[41] = 0.0;
   out_8462445713041496375[42] = 0.0;
   out_8462445713041496375[43] = 0.0;
   out_8462445713041496375[44] = 0.0;
   out_8462445713041496375[45] = 0.0;
   out_8462445713041496375[46] = 0.0;
   out_8462445713041496375[47] = 0.0;
   out_8462445713041496375[48] = 0.0;
   out_8462445713041496375[49] = 0.0;
   out_8462445713041496375[50] = 0.0;
   out_8462445713041496375[51] = 0.0;
   out_8462445713041496375[52] = 0.0;
   out_8462445713041496375[53] = 0.0;
   out_8462445713041496375[54] = 0.0;
   out_8462445713041496375[55] = 0.0;
   out_8462445713041496375[56] = 0.0;
   out_8462445713041496375[57] = 1.0;
   out_8462445713041496375[58] = 0.0;
   out_8462445713041496375[59] = 0.0;
   out_8462445713041496375[60] = 0.0;
   out_8462445713041496375[61] = 0.0;
   out_8462445713041496375[62] = 0.0;
   out_8462445713041496375[63] = 0.0;
   out_8462445713041496375[64] = 0.0;
   out_8462445713041496375[65] = 0.0;
   out_8462445713041496375[66] = 0.0;
   out_8462445713041496375[67] = 0.0;
   out_8462445713041496375[68] = 0.0;
   out_8462445713041496375[69] = 0.0;
   out_8462445713041496375[70] = 0.0;
   out_8462445713041496375[71] = 0.0;
   out_8462445713041496375[72] = 0.0;
   out_8462445713041496375[73] = 0.0;
   out_8462445713041496375[74] = 0.0;
   out_8462445713041496375[75] = 0.0;
   out_8462445713041496375[76] = 1.0;
   out_8462445713041496375[77] = 0.0;
   out_8462445713041496375[78] = 0.0;
   out_8462445713041496375[79] = 0.0;
   out_8462445713041496375[80] = 0.0;
   out_8462445713041496375[81] = 0.0;
   out_8462445713041496375[82] = 0.0;
   out_8462445713041496375[83] = 0.0;
   out_8462445713041496375[84] = 0.0;
   out_8462445713041496375[85] = 0.0;
   out_8462445713041496375[86] = 0.0;
   out_8462445713041496375[87] = 0.0;
   out_8462445713041496375[88] = 0.0;
   out_8462445713041496375[89] = 0.0;
   out_8462445713041496375[90] = 0.0;
   out_8462445713041496375[91] = 0.0;
   out_8462445713041496375[92] = 0.0;
   out_8462445713041496375[93] = 0.0;
   out_8462445713041496375[94] = 0.0;
   out_8462445713041496375[95] = 1.0;
   out_8462445713041496375[96] = 0.0;
   out_8462445713041496375[97] = 0.0;
   out_8462445713041496375[98] = 0.0;
   out_8462445713041496375[99] = 0.0;
   out_8462445713041496375[100] = 0.0;
   out_8462445713041496375[101] = 0.0;
   out_8462445713041496375[102] = 0.0;
   out_8462445713041496375[103] = 0.0;
   out_8462445713041496375[104] = 0.0;
   out_8462445713041496375[105] = 0.0;
   out_8462445713041496375[106] = 0.0;
   out_8462445713041496375[107] = 0.0;
   out_8462445713041496375[108] = 0.0;
   out_8462445713041496375[109] = 0.0;
   out_8462445713041496375[110] = 0.0;
   out_8462445713041496375[111] = 0.0;
   out_8462445713041496375[112] = 0.0;
   out_8462445713041496375[113] = 0.0;
   out_8462445713041496375[114] = 1.0;
   out_8462445713041496375[115] = 0.0;
   out_8462445713041496375[116] = 0.0;
   out_8462445713041496375[117] = 0.0;
   out_8462445713041496375[118] = 0.0;
   out_8462445713041496375[119] = 0.0;
   out_8462445713041496375[120] = 0.0;
   out_8462445713041496375[121] = 0.0;
   out_8462445713041496375[122] = 0.0;
   out_8462445713041496375[123] = 0.0;
   out_8462445713041496375[124] = 0.0;
   out_8462445713041496375[125] = 0.0;
   out_8462445713041496375[126] = 0.0;
   out_8462445713041496375[127] = 0.0;
   out_8462445713041496375[128] = 0.0;
   out_8462445713041496375[129] = 0.0;
   out_8462445713041496375[130] = 0.0;
   out_8462445713041496375[131] = 0.0;
   out_8462445713041496375[132] = 0.0;
   out_8462445713041496375[133] = 1.0;
   out_8462445713041496375[134] = 0.0;
   out_8462445713041496375[135] = 0.0;
   out_8462445713041496375[136] = 0.0;
   out_8462445713041496375[137] = 0.0;
   out_8462445713041496375[138] = 0.0;
   out_8462445713041496375[139] = 0.0;
   out_8462445713041496375[140] = 0.0;
   out_8462445713041496375[141] = 0.0;
   out_8462445713041496375[142] = 0.0;
   out_8462445713041496375[143] = 0.0;
   out_8462445713041496375[144] = 0.0;
   out_8462445713041496375[145] = 0.0;
   out_8462445713041496375[146] = 0.0;
   out_8462445713041496375[147] = 0.0;
   out_8462445713041496375[148] = 0.0;
   out_8462445713041496375[149] = 0.0;
   out_8462445713041496375[150] = 0.0;
   out_8462445713041496375[151] = 0.0;
   out_8462445713041496375[152] = 1.0;
   out_8462445713041496375[153] = 0.0;
   out_8462445713041496375[154] = 0.0;
   out_8462445713041496375[155] = 0.0;
   out_8462445713041496375[156] = 0.0;
   out_8462445713041496375[157] = 0.0;
   out_8462445713041496375[158] = 0.0;
   out_8462445713041496375[159] = 0.0;
   out_8462445713041496375[160] = 0.0;
   out_8462445713041496375[161] = 0.0;
   out_8462445713041496375[162] = 0.0;
   out_8462445713041496375[163] = 0.0;
   out_8462445713041496375[164] = 0.0;
   out_8462445713041496375[165] = 0.0;
   out_8462445713041496375[166] = 0.0;
   out_8462445713041496375[167] = 0.0;
   out_8462445713041496375[168] = 0.0;
   out_8462445713041496375[169] = 0.0;
   out_8462445713041496375[170] = 0.0;
   out_8462445713041496375[171] = 1.0;
   out_8462445713041496375[172] = 0.0;
   out_8462445713041496375[173] = 0.0;
   out_8462445713041496375[174] = 0.0;
   out_8462445713041496375[175] = 0.0;
   out_8462445713041496375[176] = 0.0;
   out_8462445713041496375[177] = 0.0;
   out_8462445713041496375[178] = 0.0;
   out_8462445713041496375[179] = 0.0;
   out_8462445713041496375[180] = 0.0;
   out_8462445713041496375[181] = 0.0;
   out_8462445713041496375[182] = 0.0;
   out_8462445713041496375[183] = 0.0;
   out_8462445713041496375[184] = 0.0;
   out_8462445713041496375[185] = 0.0;
   out_8462445713041496375[186] = 0.0;
   out_8462445713041496375[187] = 0.0;
   out_8462445713041496375[188] = 0.0;
   out_8462445713041496375[189] = 0.0;
   out_8462445713041496375[190] = 1.0;
   out_8462445713041496375[191] = 0.0;
   out_8462445713041496375[192] = 0.0;
   out_8462445713041496375[193] = 0.0;
   out_8462445713041496375[194] = 0.0;
   out_8462445713041496375[195] = 0.0;
   out_8462445713041496375[196] = 0.0;
   out_8462445713041496375[197] = 0.0;
   out_8462445713041496375[198] = 0.0;
   out_8462445713041496375[199] = 0.0;
   out_8462445713041496375[200] = 0.0;
   out_8462445713041496375[201] = 0.0;
   out_8462445713041496375[202] = 0.0;
   out_8462445713041496375[203] = 0.0;
   out_8462445713041496375[204] = 0.0;
   out_8462445713041496375[205] = 0.0;
   out_8462445713041496375[206] = 0.0;
   out_8462445713041496375[207] = 0.0;
   out_8462445713041496375[208] = 0.0;
   out_8462445713041496375[209] = 1.0;
   out_8462445713041496375[210] = 0.0;
   out_8462445713041496375[211] = 0.0;
   out_8462445713041496375[212] = 0.0;
   out_8462445713041496375[213] = 0.0;
   out_8462445713041496375[214] = 0.0;
   out_8462445713041496375[215] = 0.0;
   out_8462445713041496375[216] = 0.0;
   out_8462445713041496375[217] = 0.0;
   out_8462445713041496375[218] = 0.0;
   out_8462445713041496375[219] = 0.0;
   out_8462445713041496375[220] = 0.0;
   out_8462445713041496375[221] = 0.0;
   out_8462445713041496375[222] = 0.0;
   out_8462445713041496375[223] = 0.0;
   out_8462445713041496375[224] = 0.0;
   out_8462445713041496375[225] = 0.0;
   out_8462445713041496375[226] = 0.0;
   out_8462445713041496375[227] = 0.0;
   out_8462445713041496375[228] = 1.0;
   out_8462445713041496375[229] = 0.0;
   out_8462445713041496375[230] = 0.0;
   out_8462445713041496375[231] = 0.0;
   out_8462445713041496375[232] = 0.0;
   out_8462445713041496375[233] = 0.0;
   out_8462445713041496375[234] = 0.0;
   out_8462445713041496375[235] = 0.0;
   out_8462445713041496375[236] = 0.0;
   out_8462445713041496375[237] = 0.0;
   out_8462445713041496375[238] = 0.0;
   out_8462445713041496375[239] = 0.0;
   out_8462445713041496375[240] = 0.0;
   out_8462445713041496375[241] = 0.0;
   out_8462445713041496375[242] = 0.0;
   out_8462445713041496375[243] = 0.0;
   out_8462445713041496375[244] = 0.0;
   out_8462445713041496375[245] = 0.0;
   out_8462445713041496375[246] = 0.0;
   out_8462445713041496375[247] = 1.0;
   out_8462445713041496375[248] = 0.0;
   out_8462445713041496375[249] = 0.0;
   out_8462445713041496375[250] = 0.0;
   out_8462445713041496375[251] = 0.0;
   out_8462445713041496375[252] = 0.0;
   out_8462445713041496375[253] = 0.0;
   out_8462445713041496375[254] = 0.0;
   out_8462445713041496375[255] = 0.0;
   out_8462445713041496375[256] = 0.0;
   out_8462445713041496375[257] = 0.0;
   out_8462445713041496375[258] = 0.0;
   out_8462445713041496375[259] = 0.0;
   out_8462445713041496375[260] = 0.0;
   out_8462445713041496375[261] = 0.0;
   out_8462445713041496375[262] = 0.0;
   out_8462445713041496375[263] = 0.0;
   out_8462445713041496375[264] = 0.0;
   out_8462445713041496375[265] = 0.0;
   out_8462445713041496375[266] = 1.0;
   out_8462445713041496375[267] = 0.0;
   out_8462445713041496375[268] = 0.0;
   out_8462445713041496375[269] = 0.0;
   out_8462445713041496375[270] = 0.0;
   out_8462445713041496375[271] = 0.0;
   out_8462445713041496375[272] = 0.0;
   out_8462445713041496375[273] = 0.0;
   out_8462445713041496375[274] = 0.0;
   out_8462445713041496375[275] = 0.0;
   out_8462445713041496375[276] = 0.0;
   out_8462445713041496375[277] = 0.0;
   out_8462445713041496375[278] = 0.0;
   out_8462445713041496375[279] = 0.0;
   out_8462445713041496375[280] = 0.0;
   out_8462445713041496375[281] = 0.0;
   out_8462445713041496375[282] = 0.0;
   out_8462445713041496375[283] = 0.0;
   out_8462445713041496375[284] = 0.0;
   out_8462445713041496375[285] = 1.0;
   out_8462445713041496375[286] = 0.0;
   out_8462445713041496375[287] = 0.0;
   out_8462445713041496375[288] = 0.0;
   out_8462445713041496375[289] = 0.0;
   out_8462445713041496375[290] = 0.0;
   out_8462445713041496375[291] = 0.0;
   out_8462445713041496375[292] = 0.0;
   out_8462445713041496375[293] = 0.0;
   out_8462445713041496375[294] = 0.0;
   out_8462445713041496375[295] = 0.0;
   out_8462445713041496375[296] = 0.0;
   out_8462445713041496375[297] = 0.0;
   out_8462445713041496375[298] = 0.0;
   out_8462445713041496375[299] = 0.0;
   out_8462445713041496375[300] = 0.0;
   out_8462445713041496375[301] = 0.0;
   out_8462445713041496375[302] = 0.0;
   out_8462445713041496375[303] = 0.0;
   out_8462445713041496375[304] = 1.0;
   out_8462445713041496375[305] = 0.0;
   out_8462445713041496375[306] = 0.0;
   out_8462445713041496375[307] = 0.0;
   out_8462445713041496375[308] = 0.0;
   out_8462445713041496375[309] = 0.0;
   out_8462445713041496375[310] = 0.0;
   out_8462445713041496375[311] = 0.0;
   out_8462445713041496375[312] = 0.0;
   out_8462445713041496375[313] = 0.0;
   out_8462445713041496375[314] = 0.0;
   out_8462445713041496375[315] = 0.0;
   out_8462445713041496375[316] = 0.0;
   out_8462445713041496375[317] = 0.0;
   out_8462445713041496375[318] = 0.0;
   out_8462445713041496375[319] = 0.0;
   out_8462445713041496375[320] = 0.0;
   out_8462445713041496375[321] = 0.0;
   out_8462445713041496375[322] = 0.0;
   out_8462445713041496375[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_558382126324351870) {
   out_558382126324351870[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_558382126324351870[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_558382126324351870[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_558382126324351870[3] = dt*state[12] + state[3];
   out_558382126324351870[4] = dt*state[13] + state[4];
   out_558382126324351870[5] = dt*state[14] + state[5];
   out_558382126324351870[6] = state[6];
   out_558382126324351870[7] = state[7];
   out_558382126324351870[8] = state[8];
   out_558382126324351870[9] = state[9];
   out_558382126324351870[10] = state[10];
   out_558382126324351870[11] = state[11];
   out_558382126324351870[12] = state[12];
   out_558382126324351870[13] = state[13];
   out_558382126324351870[14] = state[14];
   out_558382126324351870[15] = state[15];
   out_558382126324351870[16] = state[16];
   out_558382126324351870[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4029050294393212241) {
   out_4029050294393212241[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4029050294393212241[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4029050294393212241[2] = 0;
   out_4029050294393212241[3] = 0;
   out_4029050294393212241[4] = 0;
   out_4029050294393212241[5] = 0;
   out_4029050294393212241[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4029050294393212241[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4029050294393212241[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4029050294393212241[9] = 0;
   out_4029050294393212241[10] = 0;
   out_4029050294393212241[11] = 0;
   out_4029050294393212241[12] = 0;
   out_4029050294393212241[13] = 0;
   out_4029050294393212241[14] = 0;
   out_4029050294393212241[15] = 0;
   out_4029050294393212241[16] = 0;
   out_4029050294393212241[17] = 0;
   out_4029050294393212241[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4029050294393212241[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4029050294393212241[20] = 0;
   out_4029050294393212241[21] = 0;
   out_4029050294393212241[22] = 0;
   out_4029050294393212241[23] = 0;
   out_4029050294393212241[24] = 0;
   out_4029050294393212241[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4029050294393212241[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4029050294393212241[27] = 0;
   out_4029050294393212241[28] = 0;
   out_4029050294393212241[29] = 0;
   out_4029050294393212241[30] = 0;
   out_4029050294393212241[31] = 0;
   out_4029050294393212241[32] = 0;
   out_4029050294393212241[33] = 0;
   out_4029050294393212241[34] = 0;
   out_4029050294393212241[35] = 0;
   out_4029050294393212241[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4029050294393212241[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4029050294393212241[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4029050294393212241[39] = 0;
   out_4029050294393212241[40] = 0;
   out_4029050294393212241[41] = 0;
   out_4029050294393212241[42] = 0;
   out_4029050294393212241[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4029050294393212241[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4029050294393212241[45] = 0;
   out_4029050294393212241[46] = 0;
   out_4029050294393212241[47] = 0;
   out_4029050294393212241[48] = 0;
   out_4029050294393212241[49] = 0;
   out_4029050294393212241[50] = 0;
   out_4029050294393212241[51] = 0;
   out_4029050294393212241[52] = 0;
   out_4029050294393212241[53] = 0;
   out_4029050294393212241[54] = 0;
   out_4029050294393212241[55] = 0;
   out_4029050294393212241[56] = 0;
   out_4029050294393212241[57] = 1;
   out_4029050294393212241[58] = 0;
   out_4029050294393212241[59] = 0;
   out_4029050294393212241[60] = 0;
   out_4029050294393212241[61] = 0;
   out_4029050294393212241[62] = 0;
   out_4029050294393212241[63] = 0;
   out_4029050294393212241[64] = 0;
   out_4029050294393212241[65] = 0;
   out_4029050294393212241[66] = dt;
   out_4029050294393212241[67] = 0;
   out_4029050294393212241[68] = 0;
   out_4029050294393212241[69] = 0;
   out_4029050294393212241[70] = 0;
   out_4029050294393212241[71] = 0;
   out_4029050294393212241[72] = 0;
   out_4029050294393212241[73] = 0;
   out_4029050294393212241[74] = 0;
   out_4029050294393212241[75] = 0;
   out_4029050294393212241[76] = 1;
   out_4029050294393212241[77] = 0;
   out_4029050294393212241[78] = 0;
   out_4029050294393212241[79] = 0;
   out_4029050294393212241[80] = 0;
   out_4029050294393212241[81] = 0;
   out_4029050294393212241[82] = 0;
   out_4029050294393212241[83] = 0;
   out_4029050294393212241[84] = 0;
   out_4029050294393212241[85] = dt;
   out_4029050294393212241[86] = 0;
   out_4029050294393212241[87] = 0;
   out_4029050294393212241[88] = 0;
   out_4029050294393212241[89] = 0;
   out_4029050294393212241[90] = 0;
   out_4029050294393212241[91] = 0;
   out_4029050294393212241[92] = 0;
   out_4029050294393212241[93] = 0;
   out_4029050294393212241[94] = 0;
   out_4029050294393212241[95] = 1;
   out_4029050294393212241[96] = 0;
   out_4029050294393212241[97] = 0;
   out_4029050294393212241[98] = 0;
   out_4029050294393212241[99] = 0;
   out_4029050294393212241[100] = 0;
   out_4029050294393212241[101] = 0;
   out_4029050294393212241[102] = 0;
   out_4029050294393212241[103] = 0;
   out_4029050294393212241[104] = dt;
   out_4029050294393212241[105] = 0;
   out_4029050294393212241[106] = 0;
   out_4029050294393212241[107] = 0;
   out_4029050294393212241[108] = 0;
   out_4029050294393212241[109] = 0;
   out_4029050294393212241[110] = 0;
   out_4029050294393212241[111] = 0;
   out_4029050294393212241[112] = 0;
   out_4029050294393212241[113] = 0;
   out_4029050294393212241[114] = 1;
   out_4029050294393212241[115] = 0;
   out_4029050294393212241[116] = 0;
   out_4029050294393212241[117] = 0;
   out_4029050294393212241[118] = 0;
   out_4029050294393212241[119] = 0;
   out_4029050294393212241[120] = 0;
   out_4029050294393212241[121] = 0;
   out_4029050294393212241[122] = 0;
   out_4029050294393212241[123] = 0;
   out_4029050294393212241[124] = 0;
   out_4029050294393212241[125] = 0;
   out_4029050294393212241[126] = 0;
   out_4029050294393212241[127] = 0;
   out_4029050294393212241[128] = 0;
   out_4029050294393212241[129] = 0;
   out_4029050294393212241[130] = 0;
   out_4029050294393212241[131] = 0;
   out_4029050294393212241[132] = 0;
   out_4029050294393212241[133] = 1;
   out_4029050294393212241[134] = 0;
   out_4029050294393212241[135] = 0;
   out_4029050294393212241[136] = 0;
   out_4029050294393212241[137] = 0;
   out_4029050294393212241[138] = 0;
   out_4029050294393212241[139] = 0;
   out_4029050294393212241[140] = 0;
   out_4029050294393212241[141] = 0;
   out_4029050294393212241[142] = 0;
   out_4029050294393212241[143] = 0;
   out_4029050294393212241[144] = 0;
   out_4029050294393212241[145] = 0;
   out_4029050294393212241[146] = 0;
   out_4029050294393212241[147] = 0;
   out_4029050294393212241[148] = 0;
   out_4029050294393212241[149] = 0;
   out_4029050294393212241[150] = 0;
   out_4029050294393212241[151] = 0;
   out_4029050294393212241[152] = 1;
   out_4029050294393212241[153] = 0;
   out_4029050294393212241[154] = 0;
   out_4029050294393212241[155] = 0;
   out_4029050294393212241[156] = 0;
   out_4029050294393212241[157] = 0;
   out_4029050294393212241[158] = 0;
   out_4029050294393212241[159] = 0;
   out_4029050294393212241[160] = 0;
   out_4029050294393212241[161] = 0;
   out_4029050294393212241[162] = 0;
   out_4029050294393212241[163] = 0;
   out_4029050294393212241[164] = 0;
   out_4029050294393212241[165] = 0;
   out_4029050294393212241[166] = 0;
   out_4029050294393212241[167] = 0;
   out_4029050294393212241[168] = 0;
   out_4029050294393212241[169] = 0;
   out_4029050294393212241[170] = 0;
   out_4029050294393212241[171] = 1;
   out_4029050294393212241[172] = 0;
   out_4029050294393212241[173] = 0;
   out_4029050294393212241[174] = 0;
   out_4029050294393212241[175] = 0;
   out_4029050294393212241[176] = 0;
   out_4029050294393212241[177] = 0;
   out_4029050294393212241[178] = 0;
   out_4029050294393212241[179] = 0;
   out_4029050294393212241[180] = 0;
   out_4029050294393212241[181] = 0;
   out_4029050294393212241[182] = 0;
   out_4029050294393212241[183] = 0;
   out_4029050294393212241[184] = 0;
   out_4029050294393212241[185] = 0;
   out_4029050294393212241[186] = 0;
   out_4029050294393212241[187] = 0;
   out_4029050294393212241[188] = 0;
   out_4029050294393212241[189] = 0;
   out_4029050294393212241[190] = 1;
   out_4029050294393212241[191] = 0;
   out_4029050294393212241[192] = 0;
   out_4029050294393212241[193] = 0;
   out_4029050294393212241[194] = 0;
   out_4029050294393212241[195] = 0;
   out_4029050294393212241[196] = 0;
   out_4029050294393212241[197] = 0;
   out_4029050294393212241[198] = 0;
   out_4029050294393212241[199] = 0;
   out_4029050294393212241[200] = 0;
   out_4029050294393212241[201] = 0;
   out_4029050294393212241[202] = 0;
   out_4029050294393212241[203] = 0;
   out_4029050294393212241[204] = 0;
   out_4029050294393212241[205] = 0;
   out_4029050294393212241[206] = 0;
   out_4029050294393212241[207] = 0;
   out_4029050294393212241[208] = 0;
   out_4029050294393212241[209] = 1;
   out_4029050294393212241[210] = 0;
   out_4029050294393212241[211] = 0;
   out_4029050294393212241[212] = 0;
   out_4029050294393212241[213] = 0;
   out_4029050294393212241[214] = 0;
   out_4029050294393212241[215] = 0;
   out_4029050294393212241[216] = 0;
   out_4029050294393212241[217] = 0;
   out_4029050294393212241[218] = 0;
   out_4029050294393212241[219] = 0;
   out_4029050294393212241[220] = 0;
   out_4029050294393212241[221] = 0;
   out_4029050294393212241[222] = 0;
   out_4029050294393212241[223] = 0;
   out_4029050294393212241[224] = 0;
   out_4029050294393212241[225] = 0;
   out_4029050294393212241[226] = 0;
   out_4029050294393212241[227] = 0;
   out_4029050294393212241[228] = 1;
   out_4029050294393212241[229] = 0;
   out_4029050294393212241[230] = 0;
   out_4029050294393212241[231] = 0;
   out_4029050294393212241[232] = 0;
   out_4029050294393212241[233] = 0;
   out_4029050294393212241[234] = 0;
   out_4029050294393212241[235] = 0;
   out_4029050294393212241[236] = 0;
   out_4029050294393212241[237] = 0;
   out_4029050294393212241[238] = 0;
   out_4029050294393212241[239] = 0;
   out_4029050294393212241[240] = 0;
   out_4029050294393212241[241] = 0;
   out_4029050294393212241[242] = 0;
   out_4029050294393212241[243] = 0;
   out_4029050294393212241[244] = 0;
   out_4029050294393212241[245] = 0;
   out_4029050294393212241[246] = 0;
   out_4029050294393212241[247] = 1;
   out_4029050294393212241[248] = 0;
   out_4029050294393212241[249] = 0;
   out_4029050294393212241[250] = 0;
   out_4029050294393212241[251] = 0;
   out_4029050294393212241[252] = 0;
   out_4029050294393212241[253] = 0;
   out_4029050294393212241[254] = 0;
   out_4029050294393212241[255] = 0;
   out_4029050294393212241[256] = 0;
   out_4029050294393212241[257] = 0;
   out_4029050294393212241[258] = 0;
   out_4029050294393212241[259] = 0;
   out_4029050294393212241[260] = 0;
   out_4029050294393212241[261] = 0;
   out_4029050294393212241[262] = 0;
   out_4029050294393212241[263] = 0;
   out_4029050294393212241[264] = 0;
   out_4029050294393212241[265] = 0;
   out_4029050294393212241[266] = 1;
   out_4029050294393212241[267] = 0;
   out_4029050294393212241[268] = 0;
   out_4029050294393212241[269] = 0;
   out_4029050294393212241[270] = 0;
   out_4029050294393212241[271] = 0;
   out_4029050294393212241[272] = 0;
   out_4029050294393212241[273] = 0;
   out_4029050294393212241[274] = 0;
   out_4029050294393212241[275] = 0;
   out_4029050294393212241[276] = 0;
   out_4029050294393212241[277] = 0;
   out_4029050294393212241[278] = 0;
   out_4029050294393212241[279] = 0;
   out_4029050294393212241[280] = 0;
   out_4029050294393212241[281] = 0;
   out_4029050294393212241[282] = 0;
   out_4029050294393212241[283] = 0;
   out_4029050294393212241[284] = 0;
   out_4029050294393212241[285] = 1;
   out_4029050294393212241[286] = 0;
   out_4029050294393212241[287] = 0;
   out_4029050294393212241[288] = 0;
   out_4029050294393212241[289] = 0;
   out_4029050294393212241[290] = 0;
   out_4029050294393212241[291] = 0;
   out_4029050294393212241[292] = 0;
   out_4029050294393212241[293] = 0;
   out_4029050294393212241[294] = 0;
   out_4029050294393212241[295] = 0;
   out_4029050294393212241[296] = 0;
   out_4029050294393212241[297] = 0;
   out_4029050294393212241[298] = 0;
   out_4029050294393212241[299] = 0;
   out_4029050294393212241[300] = 0;
   out_4029050294393212241[301] = 0;
   out_4029050294393212241[302] = 0;
   out_4029050294393212241[303] = 0;
   out_4029050294393212241[304] = 1;
   out_4029050294393212241[305] = 0;
   out_4029050294393212241[306] = 0;
   out_4029050294393212241[307] = 0;
   out_4029050294393212241[308] = 0;
   out_4029050294393212241[309] = 0;
   out_4029050294393212241[310] = 0;
   out_4029050294393212241[311] = 0;
   out_4029050294393212241[312] = 0;
   out_4029050294393212241[313] = 0;
   out_4029050294393212241[314] = 0;
   out_4029050294393212241[315] = 0;
   out_4029050294393212241[316] = 0;
   out_4029050294393212241[317] = 0;
   out_4029050294393212241[318] = 0;
   out_4029050294393212241[319] = 0;
   out_4029050294393212241[320] = 0;
   out_4029050294393212241[321] = 0;
   out_4029050294393212241[322] = 0;
   out_4029050294393212241[323] = 1;
}
void h_4(double *state, double *unused, double *out_8783227424541777081) {
   out_8783227424541777081[0] = state[6] + state[9];
   out_8783227424541777081[1] = state[7] + state[10];
   out_8783227424541777081[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6212491150824147669) {
   out_6212491150824147669[0] = 0;
   out_6212491150824147669[1] = 0;
   out_6212491150824147669[2] = 0;
   out_6212491150824147669[3] = 0;
   out_6212491150824147669[4] = 0;
   out_6212491150824147669[5] = 0;
   out_6212491150824147669[6] = 1;
   out_6212491150824147669[7] = 0;
   out_6212491150824147669[8] = 0;
   out_6212491150824147669[9] = 1;
   out_6212491150824147669[10] = 0;
   out_6212491150824147669[11] = 0;
   out_6212491150824147669[12] = 0;
   out_6212491150824147669[13] = 0;
   out_6212491150824147669[14] = 0;
   out_6212491150824147669[15] = 0;
   out_6212491150824147669[16] = 0;
   out_6212491150824147669[17] = 0;
   out_6212491150824147669[18] = 0;
   out_6212491150824147669[19] = 0;
   out_6212491150824147669[20] = 0;
   out_6212491150824147669[21] = 0;
   out_6212491150824147669[22] = 0;
   out_6212491150824147669[23] = 0;
   out_6212491150824147669[24] = 0;
   out_6212491150824147669[25] = 1;
   out_6212491150824147669[26] = 0;
   out_6212491150824147669[27] = 0;
   out_6212491150824147669[28] = 1;
   out_6212491150824147669[29] = 0;
   out_6212491150824147669[30] = 0;
   out_6212491150824147669[31] = 0;
   out_6212491150824147669[32] = 0;
   out_6212491150824147669[33] = 0;
   out_6212491150824147669[34] = 0;
   out_6212491150824147669[35] = 0;
   out_6212491150824147669[36] = 0;
   out_6212491150824147669[37] = 0;
   out_6212491150824147669[38] = 0;
   out_6212491150824147669[39] = 0;
   out_6212491150824147669[40] = 0;
   out_6212491150824147669[41] = 0;
   out_6212491150824147669[42] = 0;
   out_6212491150824147669[43] = 0;
   out_6212491150824147669[44] = 1;
   out_6212491150824147669[45] = 0;
   out_6212491150824147669[46] = 0;
   out_6212491150824147669[47] = 1;
   out_6212491150824147669[48] = 0;
   out_6212491150824147669[49] = 0;
   out_6212491150824147669[50] = 0;
   out_6212491150824147669[51] = 0;
   out_6212491150824147669[52] = 0;
   out_6212491150824147669[53] = 0;
}
void h_10(double *state, double *unused, double *out_7325827809336979243) {
   out_7325827809336979243[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7325827809336979243[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7325827809336979243[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2534632378198403998) {
   out_2534632378198403998[0] = 0;
   out_2534632378198403998[1] = 9.8100000000000005*cos(state[1]);
   out_2534632378198403998[2] = 0;
   out_2534632378198403998[3] = 0;
   out_2534632378198403998[4] = -state[8];
   out_2534632378198403998[5] = state[7];
   out_2534632378198403998[6] = 0;
   out_2534632378198403998[7] = state[5];
   out_2534632378198403998[8] = -state[4];
   out_2534632378198403998[9] = 0;
   out_2534632378198403998[10] = 0;
   out_2534632378198403998[11] = 0;
   out_2534632378198403998[12] = 1;
   out_2534632378198403998[13] = 0;
   out_2534632378198403998[14] = 0;
   out_2534632378198403998[15] = 1;
   out_2534632378198403998[16] = 0;
   out_2534632378198403998[17] = 0;
   out_2534632378198403998[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2534632378198403998[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2534632378198403998[20] = 0;
   out_2534632378198403998[21] = state[8];
   out_2534632378198403998[22] = 0;
   out_2534632378198403998[23] = -state[6];
   out_2534632378198403998[24] = -state[5];
   out_2534632378198403998[25] = 0;
   out_2534632378198403998[26] = state[3];
   out_2534632378198403998[27] = 0;
   out_2534632378198403998[28] = 0;
   out_2534632378198403998[29] = 0;
   out_2534632378198403998[30] = 0;
   out_2534632378198403998[31] = 1;
   out_2534632378198403998[32] = 0;
   out_2534632378198403998[33] = 0;
   out_2534632378198403998[34] = 1;
   out_2534632378198403998[35] = 0;
   out_2534632378198403998[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2534632378198403998[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2534632378198403998[38] = 0;
   out_2534632378198403998[39] = -state[7];
   out_2534632378198403998[40] = state[6];
   out_2534632378198403998[41] = 0;
   out_2534632378198403998[42] = state[4];
   out_2534632378198403998[43] = -state[3];
   out_2534632378198403998[44] = 0;
   out_2534632378198403998[45] = 0;
   out_2534632378198403998[46] = 0;
   out_2534632378198403998[47] = 0;
   out_2534632378198403998[48] = 0;
   out_2534632378198403998[49] = 0;
   out_2534632378198403998[50] = 1;
   out_2534632378198403998[51] = 0;
   out_2534632378198403998[52] = 0;
   out_2534632378198403998[53] = 1;
}
void h_13(double *state, double *unused, double *out_6472802215251313907) {
   out_6472802215251313907[0] = state[3];
   out_6472802215251313907[1] = state[4];
   out_6472802215251313907[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3000217325491814868) {
   out_3000217325491814868[0] = 0;
   out_3000217325491814868[1] = 0;
   out_3000217325491814868[2] = 0;
   out_3000217325491814868[3] = 1;
   out_3000217325491814868[4] = 0;
   out_3000217325491814868[5] = 0;
   out_3000217325491814868[6] = 0;
   out_3000217325491814868[7] = 0;
   out_3000217325491814868[8] = 0;
   out_3000217325491814868[9] = 0;
   out_3000217325491814868[10] = 0;
   out_3000217325491814868[11] = 0;
   out_3000217325491814868[12] = 0;
   out_3000217325491814868[13] = 0;
   out_3000217325491814868[14] = 0;
   out_3000217325491814868[15] = 0;
   out_3000217325491814868[16] = 0;
   out_3000217325491814868[17] = 0;
   out_3000217325491814868[18] = 0;
   out_3000217325491814868[19] = 0;
   out_3000217325491814868[20] = 0;
   out_3000217325491814868[21] = 0;
   out_3000217325491814868[22] = 1;
   out_3000217325491814868[23] = 0;
   out_3000217325491814868[24] = 0;
   out_3000217325491814868[25] = 0;
   out_3000217325491814868[26] = 0;
   out_3000217325491814868[27] = 0;
   out_3000217325491814868[28] = 0;
   out_3000217325491814868[29] = 0;
   out_3000217325491814868[30] = 0;
   out_3000217325491814868[31] = 0;
   out_3000217325491814868[32] = 0;
   out_3000217325491814868[33] = 0;
   out_3000217325491814868[34] = 0;
   out_3000217325491814868[35] = 0;
   out_3000217325491814868[36] = 0;
   out_3000217325491814868[37] = 0;
   out_3000217325491814868[38] = 0;
   out_3000217325491814868[39] = 0;
   out_3000217325491814868[40] = 0;
   out_3000217325491814868[41] = 1;
   out_3000217325491814868[42] = 0;
   out_3000217325491814868[43] = 0;
   out_3000217325491814868[44] = 0;
   out_3000217325491814868[45] = 0;
   out_3000217325491814868[46] = 0;
   out_3000217325491814868[47] = 0;
   out_3000217325491814868[48] = 0;
   out_3000217325491814868[49] = 0;
   out_3000217325491814868[50] = 0;
   out_3000217325491814868[51] = 0;
   out_3000217325491814868[52] = 0;
   out_3000217325491814868[53] = 0;
}
void h_14(double *state, double *unused, double *out_4879435250582758673) {
   out_4879435250582758673[0] = state[6];
   out_4879435250582758673[1] = state[7];
   out_4879435250582758673[2] = state[8];
}
void H_14(double *state, double *unused, double *out_9151464490590031651) {
   out_9151464490590031651[0] = 0;
   out_9151464490590031651[1] = 0;
   out_9151464490590031651[2] = 0;
   out_9151464490590031651[3] = 0;
   out_9151464490590031651[4] = 0;
   out_9151464490590031651[5] = 0;
   out_9151464490590031651[6] = 1;
   out_9151464490590031651[7] = 0;
   out_9151464490590031651[8] = 0;
   out_9151464490590031651[9] = 0;
   out_9151464490590031651[10] = 0;
   out_9151464490590031651[11] = 0;
   out_9151464490590031651[12] = 0;
   out_9151464490590031651[13] = 0;
   out_9151464490590031651[14] = 0;
   out_9151464490590031651[15] = 0;
   out_9151464490590031651[16] = 0;
   out_9151464490590031651[17] = 0;
   out_9151464490590031651[18] = 0;
   out_9151464490590031651[19] = 0;
   out_9151464490590031651[20] = 0;
   out_9151464490590031651[21] = 0;
   out_9151464490590031651[22] = 0;
   out_9151464490590031651[23] = 0;
   out_9151464490590031651[24] = 0;
   out_9151464490590031651[25] = 1;
   out_9151464490590031651[26] = 0;
   out_9151464490590031651[27] = 0;
   out_9151464490590031651[28] = 0;
   out_9151464490590031651[29] = 0;
   out_9151464490590031651[30] = 0;
   out_9151464490590031651[31] = 0;
   out_9151464490590031651[32] = 0;
   out_9151464490590031651[33] = 0;
   out_9151464490590031651[34] = 0;
   out_9151464490590031651[35] = 0;
   out_9151464490590031651[36] = 0;
   out_9151464490590031651[37] = 0;
   out_9151464490590031651[38] = 0;
   out_9151464490590031651[39] = 0;
   out_9151464490590031651[40] = 0;
   out_9151464490590031651[41] = 0;
   out_9151464490590031651[42] = 0;
   out_9151464490590031651[43] = 0;
   out_9151464490590031651[44] = 1;
   out_9151464490590031651[45] = 0;
   out_9151464490590031651[46] = 0;
   out_9151464490590031651[47] = 0;
   out_9151464490590031651[48] = 0;
   out_9151464490590031651[49] = 0;
   out_9151464490590031651[50] = 0;
   out_9151464490590031651[51] = 0;
   out_9151464490590031651[52] = 0;
   out_9151464490590031651[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8990574607104002948) {
  err_fun(nom_x, delta_x, out_8990574607104002948);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2538837772411471979) {
  inv_err_fun(nom_x, true_x, out_2538837772411471979);
}
void pose_H_mod_fun(double *state, double *out_8462445713041496375) {
  H_mod_fun(state, out_8462445713041496375);
}
void pose_f_fun(double *state, double dt, double *out_558382126324351870) {
  f_fun(state,  dt, out_558382126324351870);
}
void pose_F_fun(double *state, double dt, double *out_4029050294393212241) {
  F_fun(state,  dt, out_4029050294393212241);
}
void pose_h_4(double *state, double *unused, double *out_8783227424541777081) {
  h_4(state, unused, out_8783227424541777081);
}
void pose_H_4(double *state, double *unused, double *out_6212491150824147669) {
  H_4(state, unused, out_6212491150824147669);
}
void pose_h_10(double *state, double *unused, double *out_7325827809336979243) {
  h_10(state, unused, out_7325827809336979243);
}
void pose_H_10(double *state, double *unused, double *out_2534632378198403998) {
  H_10(state, unused, out_2534632378198403998);
}
void pose_h_13(double *state, double *unused, double *out_6472802215251313907) {
  h_13(state, unused, out_6472802215251313907);
}
void pose_H_13(double *state, double *unused, double *out_3000217325491814868) {
  H_13(state, unused, out_3000217325491814868);
}
void pose_h_14(double *state, double *unused, double *out_4879435250582758673) {
  h_14(state, unused, out_4879435250582758673);
}
void pose_H_14(double *state, double *unused, double *out_9151464490590031651) {
  H_14(state, unused, out_9151464490590031651);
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
