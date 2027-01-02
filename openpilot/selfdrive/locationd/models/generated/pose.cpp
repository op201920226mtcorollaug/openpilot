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
void err_fun(double *nom_x, double *delta_x, double *out_7434209664407959409) {
   out_7434209664407959409[0] = delta_x[0] + nom_x[0];
   out_7434209664407959409[1] = delta_x[1] + nom_x[1];
   out_7434209664407959409[2] = delta_x[2] + nom_x[2];
   out_7434209664407959409[3] = delta_x[3] + nom_x[3];
   out_7434209664407959409[4] = delta_x[4] + nom_x[4];
   out_7434209664407959409[5] = delta_x[5] + nom_x[5];
   out_7434209664407959409[6] = delta_x[6] + nom_x[6];
   out_7434209664407959409[7] = delta_x[7] + nom_x[7];
   out_7434209664407959409[8] = delta_x[8] + nom_x[8];
   out_7434209664407959409[9] = delta_x[9] + nom_x[9];
   out_7434209664407959409[10] = delta_x[10] + nom_x[10];
   out_7434209664407959409[11] = delta_x[11] + nom_x[11];
   out_7434209664407959409[12] = delta_x[12] + nom_x[12];
   out_7434209664407959409[13] = delta_x[13] + nom_x[13];
   out_7434209664407959409[14] = delta_x[14] + nom_x[14];
   out_7434209664407959409[15] = delta_x[15] + nom_x[15];
   out_7434209664407959409[16] = delta_x[16] + nom_x[16];
   out_7434209664407959409[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1064775178516471219) {
   out_1064775178516471219[0] = -nom_x[0] + true_x[0];
   out_1064775178516471219[1] = -nom_x[1] + true_x[1];
   out_1064775178516471219[2] = -nom_x[2] + true_x[2];
   out_1064775178516471219[3] = -nom_x[3] + true_x[3];
   out_1064775178516471219[4] = -nom_x[4] + true_x[4];
   out_1064775178516471219[5] = -nom_x[5] + true_x[5];
   out_1064775178516471219[6] = -nom_x[6] + true_x[6];
   out_1064775178516471219[7] = -nom_x[7] + true_x[7];
   out_1064775178516471219[8] = -nom_x[8] + true_x[8];
   out_1064775178516471219[9] = -nom_x[9] + true_x[9];
   out_1064775178516471219[10] = -nom_x[10] + true_x[10];
   out_1064775178516471219[11] = -nom_x[11] + true_x[11];
   out_1064775178516471219[12] = -nom_x[12] + true_x[12];
   out_1064775178516471219[13] = -nom_x[13] + true_x[13];
   out_1064775178516471219[14] = -nom_x[14] + true_x[14];
   out_1064775178516471219[15] = -nom_x[15] + true_x[15];
   out_1064775178516471219[16] = -nom_x[16] + true_x[16];
   out_1064775178516471219[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2510575915899031871) {
   out_2510575915899031871[0] = 1.0;
   out_2510575915899031871[1] = 0.0;
   out_2510575915899031871[2] = 0.0;
   out_2510575915899031871[3] = 0.0;
   out_2510575915899031871[4] = 0.0;
   out_2510575915899031871[5] = 0.0;
   out_2510575915899031871[6] = 0.0;
   out_2510575915899031871[7] = 0.0;
   out_2510575915899031871[8] = 0.0;
   out_2510575915899031871[9] = 0.0;
   out_2510575915899031871[10] = 0.0;
   out_2510575915899031871[11] = 0.0;
   out_2510575915899031871[12] = 0.0;
   out_2510575915899031871[13] = 0.0;
   out_2510575915899031871[14] = 0.0;
   out_2510575915899031871[15] = 0.0;
   out_2510575915899031871[16] = 0.0;
   out_2510575915899031871[17] = 0.0;
   out_2510575915899031871[18] = 0.0;
   out_2510575915899031871[19] = 1.0;
   out_2510575915899031871[20] = 0.0;
   out_2510575915899031871[21] = 0.0;
   out_2510575915899031871[22] = 0.0;
   out_2510575915899031871[23] = 0.0;
   out_2510575915899031871[24] = 0.0;
   out_2510575915899031871[25] = 0.0;
   out_2510575915899031871[26] = 0.0;
   out_2510575915899031871[27] = 0.0;
   out_2510575915899031871[28] = 0.0;
   out_2510575915899031871[29] = 0.0;
   out_2510575915899031871[30] = 0.0;
   out_2510575915899031871[31] = 0.0;
   out_2510575915899031871[32] = 0.0;
   out_2510575915899031871[33] = 0.0;
   out_2510575915899031871[34] = 0.0;
   out_2510575915899031871[35] = 0.0;
   out_2510575915899031871[36] = 0.0;
   out_2510575915899031871[37] = 0.0;
   out_2510575915899031871[38] = 1.0;
   out_2510575915899031871[39] = 0.0;
   out_2510575915899031871[40] = 0.0;
   out_2510575915899031871[41] = 0.0;
   out_2510575915899031871[42] = 0.0;
   out_2510575915899031871[43] = 0.0;
   out_2510575915899031871[44] = 0.0;
   out_2510575915899031871[45] = 0.0;
   out_2510575915899031871[46] = 0.0;
   out_2510575915899031871[47] = 0.0;
   out_2510575915899031871[48] = 0.0;
   out_2510575915899031871[49] = 0.0;
   out_2510575915899031871[50] = 0.0;
   out_2510575915899031871[51] = 0.0;
   out_2510575915899031871[52] = 0.0;
   out_2510575915899031871[53] = 0.0;
   out_2510575915899031871[54] = 0.0;
   out_2510575915899031871[55] = 0.0;
   out_2510575915899031871[56] = 0.0;
   out_2510575915899031871[57] = 1.0;
   out_2510575915899031871[58] = 0.0;
   out_2510575915899031871[59] = 0.0;
   out_2510575915899031871[60] = 0.0;
   out_2510575915899031871[61] = 0.0;
   out_2510575915899031871[62] = 0.0;
   out_2510575915899031871[63] = 0.0;
   out_2510575915899031871[64] = 0.0;
   out_2510575915899031871[65] = 0.0;
   out_2510575915899031871[66] = 0.0;
   out_2510575915899031871[67] = 0.0;
   out_2510575915899031871[68] = 0.0;
   out_2510575915899031871[69] = 0.0;
   out_2510575915899031871[70] = 0.0;
   out_2510575915899031871[71] = 0.0;
   out_2510575915899031871[72] = 0.0;
   out_2510575915899031871[73] = 0.0;
   out_2510575915899031871[74] = 0.0;
   out_2510575915899031871[75] = 0.0;
   out_2510575915899031871[76] = 1.0;
   out_2510575915899031871[77] = 0.0;
   out_2510575915899031871[78] = 0.0;
   out_2510575915899031871[79] = 0.0;
   out_2510575915899031871[80] = 0.0;
   out_2510575915899031871[81] = 0.0;
   out_2510575915899031871[82] = 0.0;
   out_2510575915899031871[83] = 0.0;
   out_2510575915899031871[84] = 0.0;
   out_2510575915899031871[85] = 0.0;
   out_2510575915899031871[86] = 0.0;
   out_2510575915899031871[87] = 0.0;
   out_2510575915899031871[88] = 0.0;
   out_2510575915899031871[89] = 0.0;
   out_2510575915899031871[90] = 0.0;
   out_2510575915899031871[91] = 0.0;
   out_2510575915899031871[92] = 0.0;
   out_2510575915899031871[93] = 0.0;
   out_2510575915899031871[94] = 0.0;
   out_2510575915899031871[95] = 1.0;
   out_2510575915899031871[96] = 0.0;
   out_2510575915899031871[97] = 0.0;
   out_2510575915899031871[98] = 0.0;
   out_2510575915899031871[99] = 0.0;
   out_2510575915899031871[100] = 0.0;
   out_2510575915899031871[101] = 0.0;
   out_2510575915899031871[102] = 0.0;
   out_2510575915899031871[103] = 0.0;
   out_2510575915899031871[104] = 0.0;
   out_2510575915899031871[105] = 0.0;
   out_2510575915899031871[106] = 0.0;
   out_2510575915899031871[107] = 0.0;
   out_2510575915899031871[108] = 0.0;
   out_2510575915899031871[109] = 0.0;
   out_2510575915899031871[110] = 0.0;
   out_2510575915899031871[111] = 0.0;
   out_2510575915899031871[112] = 0.0;
   out_2510575915899031871[113] = 0.0;
   out_2510575915899031871[114] = 1.0;
   out_2510575915899031871[115] = 0.0;
   out_2510575915899031871[116] = 0.0;
   out_2510575915899031871[117] = 0.0;
   out_2510575915899031871[118] = 0.0;
   out_2510575915899031871[119] = 0.0;
   out_2510575915899031871[120] = 0.0;
   out_2510575915899031871[121] = 0.0;
   out_2510575915899031871[122] = 0.0;
   out_2510575915899031871[123] = 0.0;
   out_2510575915899031871[124] = 0.0;
   out_2510575915899031871[125] = 0.0;
   out_2510575915899031871[126] = 0.0;
   out_2510575915899031871[127] = 0.0;
   out_2510575915899031871[128] = 0.0;
   out_2510575915899031871[129] = 0.0;
   out_2510575915899031871[130] = 0.0;
   out_2510575915899031871[131] = 0.0;
   out_2510575915899031871[132] = 0.0;
   out_2510575915899031871[133] = 1.0;
   out_2510575915899031871[134] = 0.0;
   out_2510575915899031871[135] = 0.0;
   out_2510575915899031871[136] = 0.0;
   out_2510575915899031871[137] = 0.0;
   out_2510575915899031871[138] = 0.0;
   out_2510575915899031871[139] = 0.0;
   out_2510575915899031871[140] = 0.0;
   out_2510575915899031871[141] = 0.0;
   out_2510575915899031871[142] = 0.0;
   out_2510575915899031871[143] = 0.0;
   out_2510575915899031871[144] = 0.0;
   out_2510575915899031871[145] = 0.0;
   out_2510575915899031871[146] = 0.0;
   out_2510575915899031871[147] = 0.0;
   out_2510575915899031871[148] = 0.0;
   out_2510575915899031871[149] = 0.0;
   out_2510575915899031871[150] = 0.0;
   out_2510575915899031871[151] = 0.0;
   out_2510575915899031871[152] = 1.0;
   out_2510575915899031871[153] = 0.0;
   out_2510575915899031871[154] = 0.0;
   out_2510575915899031871[155] = 0.0;
   out_2510575915899031871[156] = 0.0;
   out_2510575915899031871[157] = 0.0;
   out_2510575915899031871[158] = 0.0;
   out_2510575915899031871[159] = 0.0;
   out_2510575915899031871[160] = 0.0;
   out_2510575915899031871[161] = 0.0;
   out_2510575915899031871[162] = 0.0;
   out_2510575915899031871[163] = 0.0;
   out_2510575915899031871[164] = 0.0;
   out_2510575915899031871[165] = 0.0;
   out_2510575915899031871[166] = 0.0;
   out_2510575915899031871[167] = 0.0;
   out_2510575915899031871[168] = 0.0;
   out_2510575915899031871[169] = 0.0;
   out_2510575915899031871[170] = 0.0;
   out_2510575915899031871[171] = 1.0;
   out_2510575915899031871[172] = 0.0;
   out_2510575915899031871[173] = 0.0;
   out_2510575915899031871[174] = 0.0;
   out_2510575915899031871[175] = 0.0;
   out_2510575915899031871[176] = 0.0;
   out_2510575915899031871[177] = 0.0;
   out_2510575915899031871[178] = 0.0;
   out_2510575915899031871[179] = 0.0;
   out_2510575915899031871[180] = 0.0;
   out_2510575915899031871[181] = 0.0;
   out_2510575915899031871[182] = 0.0;
   out_2510575915899031871[183] = 0.0;
   out_2510575915899031871[184] = 0.0;
   out_2510575915899031871[185] = 0.0;
   out_2510575915899031871[186] = 0.0;
   out_2510575915899031871[187] = 0.0;
   out_2510575915899031871[188] = 0.0;
   out_2510575915899031871[189] = 0.0;
   out_2510575915899031871[190] = 1.0;
   out_2510575915899031871[191] = 0.0;
   out_2510575915899031871[192] = 0.0;
   out_2510575915899031871[193] = 0.0;
   out_2510575915899031871[194] = 0.0;
   out_2510575915899031871[195] = 0.0;
   out_2510575915899031871[196] = 0.0;
   out_2510575915899031871[197] = 0.0;
   out_2510575915899031871[198] = 0.0;
   out_2510575915899031871[199] = 0.0;
   out_2510575915899031871[200] = 0.0;
   out_2510575915899031871[201] = 0.0;
   out_2510575915899031871[202] = 0.0;
   out_2510575915899031871[203] = 0.0;
   out_2510575915899031871[204] = 0.0;
   out_2510575915899031871[205] = 0.0;
   out_2510575915899031871[206] = 0.0;
   out_2510575915899031871[207] = 0.0;
   out_2510575915899031871[208] = 0.0;
   out_2510575915899031871[209] = 1.0;
   out_2510575915899031871[210] = 0.0;
   out_2510575915899031871[211] = 0.0;
   out_2510575915899031871[212] = 0.0;
   out_2510575915899031871[213] = 0.0;
   out_2510575915899031871[214] = 0.0;
   out_2510575915899031871[215] = 0.0;
   out_2510575915899031871[216] = 0.0;
   out_2510575915899031871[217] = 0.0;
   out_2510575915899031871[218] = 0.0;
   out_2510575915899031871[219] = 0.0;
   out_2510575915899031871[220] = 0.0;
   out_2510575915899031871[221] = 0.0;
   out_2510575915899031871[222] = 0.0;
   out_2510575915899031871[223] = 0.0;
   out_2510575915899031871[224] = 0.0;
   out_2510575915899031871[225] = 0.0;
   out_2510575915899031871[226] = 0.0;
   out_2510575915899031871[227] = 0.0;
   out_2510575915899031871[228] = 1.0;
   out_2510575915899031871[229] = 0.0;
   out_2510575915899031871[230] = 0.0;
   out_2510575915899031871[231] = 0.0;
   out_2510575915899031871[232] = 0.0;
   out_2510575915899031871[233] = 0.0;
   out_2510575915899031871[234] = 0.0;
   out_2510575915899031871[235] = 0.0;
   out_2510575915899031871[236] = 0.0;
   out_2510575915899031871[237] = 0.0;
   out_2510575915899031871[238] = 0.0;
   out_2510575915899031871[239] = 0.0;
   out_2510575915899031871[240] = 0.0;
   out_2510575915899031871[241] = 0.0;
   out_2510575915899031871[242] = 0.0;
   out_2510575915899031871[243] = 0.0;
   out_2510575915899031871[244] = 0.0;
   out_2510575915899031871[245] = 0.0;
   out_2510575915899031871[246] = 0.0;
   out_2510575915899031871[247] = 1.0;
   out_2510575915899031871[248] = 0.0;
   out_2510575915899031871[249] = 0.0;
   out_2510575915899031871[250] = 0.0;
   out_2510575915899031871[251] = 0.0;
   out_2510575915899031871[252] = 0.0;
   out_2510575915899031871[253] = 0.0;
   out_2510575915899031871[254] = 0.0;
   out_2510575915899031871[255] = 0.0;
   out_2510575915899031871[256] = 0.0;
   out_2510575915899031871[257] = 0.0;
   out_2510575915899031871[258] = 0.0;
   out_2510575915899031871[259] = 0.0;
   out_2510575915899031871[260] = 0.0;
   out_2510575915899031871[261] = 0.0;
   out_2510575915899031871[262] = 0.0;
   out_2510575915899031871[263] = 0.0;
   out_2510575915899031871[264] = 0.0;
   out_2510575915899031871[265] = 0.0;
   out_2510575915899031871[266] = 1.0;
   out_2510575915899031871[267] = 0.0;
   out_2510575915899031871[268] = 0.0;
   out_2510575915899031871[269] = 0.0;
   out_2510575915899031871[270] = 0.0;
   out_2510575915899031871[271] = 0.0;
   out_2510575915899031871[272] = 0.0;
   out_2510575915899031871[273] = 0.0;
   out_2510575915899031871[274] = 0.0;
   out_2510575915899031871[275] = 0.0;
   out_2510575915899031871[276] = 0.0;
   out_2510575915899031871[277] = 0.0;
   out_2510575915899031871[278] = 0.0;
   out_2510575915899031871[279] = 0.0;
   out_2510575915899031871[280] = 0.0;
   out_2510575915899031871[281] = 0.0;
   out_2510575915899031871[282] = 0.0;
   out_2510575915899031871[283] = 0.0;
   out_2510575915899031871[284] = 0.0;
   out_2510575915899031871[285] = 1.0;
   out_2510575915899031871[286] = 0.0;
   out_2510575915899031871[287] = 0.0;
   out_2510575915899031871[288] = 0.0;
   out_2510575915899031871[289] = 0.0;
   out_2510575915899031871[290] = 0.0;
   out_2510575915899031871[291] = 0.0;
   out_2510575915899031871[292] = 0.0;
   out_2510575915899031871[293] = 0.0;
   out_2510575915899031871[294] = 0.0;
   out_2510575915899031871[295] = 0.0;
   out_2510575915899031871[296] = 0.0;
   out_2510575915899031871[297] = 0.0;
   out_2510575915899031871[298] = 0.0;
   out_2510575915899031871[299] = 0.0;
   out_2510575915899031871[300] = 0.0;
   out_2510575915899031871[301] = 0.0;
   out_2510575915899031871[302] = 0.0;
   out_2510575915899031871[303] = 0.0;
   out_2510575915899031871[304] = 1.0;
   out_2510575915899031871[305] = 0.0;
   out_2510575915899031871[306] = 0.0;
   out_2510575915899031871[307] = 0.0;
   out_2510575915899031871[308] = 0.0;
   out_2510575915899031871[309] = 0.0;
   out_2510575915899031871[310] = 0.0;
   out_2510575915899031871[311] = 0.0;
   out_2510575915899031871[312] = 0.0;
   out_2510575915899031871[313] = 0.0;
   out_2510575915899031871[314] = 0.0;
   out_2510575915899031871[315] = 0.0;
   out_2510575915899031871[316] = 0.0;
   out_2510575915899031871[317] = 0.0;
   out_2510575915899031871[318] = 0.0;
   out_2510575915899031871[319] = 0.0;
   out_2510575915899031871[320] = 0.0;
   out_2510575915899031871[321] = 0.0;
   out_2510575915899031871[322] = 0.0;
   out_2510575915899031871[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3880428141903806340) {
   out_3880428141903806340[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3880428141903806340[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3880428141903806340[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3880428141903806340[3] = dt*state[12] + state[3];
   out_3880428141903806340[4] = dt*state[13] + state[4];
   out_3880428141903806340[5] = dt*state[14] + state[5];
   out_3880428141903806340[6] = state[6];
   out_3880428141903806340[7] = state[7];
   out_3880428141903806340[8] = state[8];
   out_3880428141903806340[9] = state[9];
   out_3880428141903806340[10] = state[10];
   out_3880428141903806340[11] = state[11];
   out_3880428141903806340[12] = state[12];
   out_3880428141903806340[13] = state[13];
   out_3880428141903806340[14] = state[14];
   out_3880428141903806340[15] = state[15];
   out_3880428141903806340[16] = state[16];
   out_3880428141903806340[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7293143442238321307) {
   out_7293143442238321307[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7293143442238321307[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7293143442238321307[2] = 0;
   out_7293143442238321307[3] = 0;
   out_7293143442238321307[4] = 0;
   out_7293143442238321307[5] = 0;
   out_7293143442238321307[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7293143442238321307[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7293143442238321307[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7293143442238321307[9] = 0;
   out_7293143442238321307[10] = 0;
   out_7293143442238321307[11] = 0;
   out_7293143442238321307[12] = 0;
   out_7293143442238321307[13] = 0;
   out_7293143442238321307[14] = 0;
   out_7293143442238321307[15] = 0;
   out_7293143442238321307[16] = 0;
   out_7293143442238321307[17] = 0;
   out_7293143442238321307[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7293143442238321307[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7293143442238321307[20] = 0;
   out_7293143442238321307[21] = 0;
   out_7293143442238321307[22] = 0;
   out_7293143442238321307[23] = 0;
   out_7293143442238321307[24] = 0;
   out_7293143442238321307[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7293143442238321307[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7293143442238321307[27] = 0;
   out_7293143442238321307[28] = 0;
   out_7293143442238321307[29] = 0;
   out_7293143442238321307[30] = 0;
   out_7293143442238321307[31] = 0;
   out_7293143442238321307[32] = 0;
   out_7293143442238321307[33] = 0;
   out_7293143442238321307[34] = 0;
   out_7293143442238321307[35] = 0;
   out_7293143442238321307[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7293143442238321307[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7293143442238321307[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7293143442238321307[39] = 0;
   out_7293143442238321307[40] = 0;
   out_7293143442238321307[41] = 0;
   out_7293143442238321307[42] = 0;
   out_7293143442238321307[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7293143442238321307[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7293143442238321307[45] = 0;
   out_7293143442238321307[46] = 0;
   out_7293143442238321307[47] = 0;
   out_7293143442238321307[48] = 0;
   out_7293143442238321307[49] = 0;
   out_7293143442238321307[50] = 0;
   out_7293143442238321307[51] = 0;
   out_7293143442238321307[52] = 0;
   out_7293143442238321307[53] = 0;
   out_7293143442238321307[54] = 0;
   out_7293143442238321307[55] = 0;
   out_7293143442238321307[56] = 0;
   out_7293143442238321307[57] = 1;
   out_7293143442238321307[58] = 0;
   out_7293143442238321307[59] = 0;
   out_7293143442238321307[60] = 0;
   out_7293143442238321307[61] = 0;
   out_7293143442238321307[62] = 0;
   out_7293143442238321307[63] = 0;
   out_7293143442238321307[64] = 0;
   out_7293143442238321307[65] = 0;
   out_7293143442238321307[66] = dt;
   out_7293143442238321307[67] = 0;
   out_7293143442238321307[68] = 0;
   out_7293143442238321307[69] = 0;
   out_7293143442238321307[70] = 0;
   out_7293143442238321307[71] = 0;
   out_7293143442238321307[72] = 0;
   out_7293143442238321307[73] = 0;
   out_7293143442238321307[74] = 0;
   out_7293143442238321307[75] = 0;
   out_7293143442238321307[76] = 1;
   out_7293143442238321307[77] = 0;
   out_7293143442238321307[78] = 0;
   out_7293143442238321307[79] = 0;
   out_7293143442238321307[80] = 0;
   out_7293143442238321307[81] = 0;
   out_7293143442238321307[82] = 0;
   out_7293143442238321307[83] = 0;
   out_7293143442238321307[84] = 0;
   out_7293143442238321307[85] = dt;
   out_7293143442238321307[86] = 0;
   out_7293143442238321307[87] = 0;
   out_7293143442238321307[88] = 0;
   out_7293143442238321307[89] = 0;
   out_7293143442238321307[90] = 0;
   out_7293143442238321307[91] = 0;
   out_7293143442238321307[92] = 0;
   out_7293143442238321307[93] = 0;
   out_7293143442238321307[94] = 0;
   out_7293143442238321307[95] = 1;
   out_7293143442238321307[96] = 0;
   out_7293143442238321307[97] = 0;
   out_7293143442238321307[98] = 0;
   out_7293143442238321307[99] = 0;
   out_7293143442238321307[100] = 0;
   out_7293143442238321307[101] = 0;
   out_7293143442238321307[102] = 0;
   out_7293143442238321307[103] = 0;
   out_7293143442238321307[104] = dt;
   out_7293143442238321307[105] = 0;
   out_7293143442238321307[106] = 0;
   out_7293143442238321307[107] = 0;
   out_7293143442238321307[108] = 0;
   out_7293143442238321307[109] = 0;
   out_7293143442238321307[110] = 0;
   out_7293143442238321307[111] = 0;
   out_7293143442238321307[112] = 0;
   out_7293143442238321307[113] = 0;
   out_7293143442238321307[114] = 1;
   out_7293143442238321307[115] = 0;
   out_7293143442238321307[116] = 0;
   out_7293143442238321307[117] = 0;
   out_7293143442238321307[118] = 0;
   out_7293143442238321307[119] = 0;
   out_7293143442238321307[120] = 0;
   out_7293143442238321307[121] = 0;
   out_7293143442238321307[122] = 0;
   out_7293143442238321307[123] = 0;
   out_7293143442238321307[124] = 0;
   out_7293143442238321307[125] = 0;
   out_7293143442238321307[126] = 0;
   out_7293143442238321307[127] = 0;
   out_7293143442238321307[128] = 0;
   out_7293143442238321307[129] = 0;
   out_7293143442238321307[130] = 0;
   out_7293143442238321307[131] = 0;
   out_7293143442238321307[132] = 0;
   out_7293143442238321307[133] = 1;
   out_7293143442238321307[134] = 0;
   out_7293143442238321307[135] = 0;
   out_7293143442238321307[136] = 0;
   out_7293143442238321307[137] = 0;
   out_7293143442238321307[138] = 0;
   out_7293143442238321307[139] = 0;
   out_7293143442238321307[140] = 0;
   out_7293143442238321307[141] = 0;
   out_7293143442238321307[142] = 0;
   out_7293143442238321307[143] = 0;
   out_7293143442238321307[144] = 0;
   out_7293143442238321307[145] = 0;
   out_7293143442238321307[146] = 0;
   out_7293143442238321307[147] = 0;
   out_7293143442238321307[148] = 0;
   out_7293143442238321307[149] = 0;
   out_7293143442238321307[150] = 0;
   out_7293143442238321307[151] = 0;
   out_7293143442238321307[152] = 1;
   out_7293143442238321307[153] = 0;
   out_7293143442238321307[154] = 0;
   out_7293143442238321307[155] = 0;
   out_7293143442238321307[156] = 0;
   out_7293143442238321307[157] = 0;
   out_7293143442238321307[158] = 0;
   out_7293143442238321307[159] = 0;
   out_7293143442238321307[160] = 0;
   out_7293143442238321307[161] = 0;
   out_7293143442238321307[162] = 0;
   out_7293143442238321307[163] = 0;
   out_7293143442238321307[164] = 0;
   out_7293143442238321307[165] = 0;
   out_7293143442238321307[166] = 0;
   out_7293143442238321307[167] = 0;
   out_7293143442238321307[168] = 0;
   out_7293143442238321307[169] = 0;
   out_7293143442238321307[170] = 0;
   out_7293143442238321307[171] = 1;
   out_7293143442238321307[172] = 0;
   out_7293143442238321307[173] = 0;
   out_7293143442238321307[174] = 0;
   out_7293143442238321307[175] = 0;
   out_7293143442238321307[176] = 0;
   out_7293143442238321307[177] = 0;
   out_7293143442238321307[178] = 0;
   out_7293143442238321307[179] = 0;
   out_7293143442238321307[180] = 0;
   out_7293143442238321307[181] = 0;
   out_7293143442238321307[182] = 0;
   out_7293143442238321307[183] = 0;
   out_7293143442238321307[184] = 0;
   out_7293143442238321307[185] = 0;
   out_7293143442238321307[186] = 0;
   out_7293143442238321307[187] = 0;
   out_7293143442238321307[188] = 0;
   out_7293143442238321307[189] = 0;
   out_7293143442238321307[190] = 1;
   out_7293143442238321307[191] = 0;
   out_7293143442238321307[192] = 0;
   out_7293143442238321307[193] = 0;
   out_7293143442238321307[194] = 0;
   out_7293143442238321307[195] = 0;
   out_7293143442238321307[196] = 0;
   out_7293143442238321307[197] = 0;
   out_7293143442238321307[198] = 0;
   out_7293143442238321307[199] = 0;
   out_7293143442238321307[200] = 0;
   out_7293143442238321307[201] = 0;
   out_7293143442238321307[202] = 0;
   out_7293143442238321307[203] = 0;
   out_7293143442238321307[204] = 0;
   out_7293143442238321307[205] = 0;
   out_7293143442238321307[206] = 0;
   out_7293143442238321307[207] = 0;
   out_7293143442238321307[208] = 0;
   out_7293143442238321307[209] = 1;
   out_7293143442238321307[210] = 0;
   out_7293143442238321307[211] = 0;
   out_7293143442238321307[212] = 0;
   out_7293143442238321307[213] = 0;
   out_7293143442238321307[214] = 0;
   out_7293143442238321307[215] = 0;
   out_7293143442238321307[216] = 0;
   out_7293143442238321307[217] = 0;
   out_7293143442238321307[218] = 0;
   out_7293143442238321307[219] = 0;
   out_7293143442238321307[220] = 0;
   out_7293143442238321307[221] = 0;
   out_7293143442238321307[222] = 0;
   out_7293143442238321307[223] = 0;
   out_7293143442238321307[224] = 0;
   out_7293143442238321307[225] = 0;
   out_7293143442238321307[226] = 0;
   out_7293143442238321307[227] = 0;
   out_7293143442238321307[228] = 1;
   out_7293143442238321307[229] = 0;
   out_7293143442238321307[230] = 0;
   out_7293143442238321307[231] = 0;
   out_7293143442238321307[232] = 0;
   out_7293143442238321307[233] = 0;
   out_7293143442238321307[234] = 0;
   out_7293143442238321307[235] = 0;
   out_7293143442238321307[236] = 0;
   out_7293143442238321307[237] = 0;
   out_7293143442238321307[238] = 0;
   out_7293143442238321307[239] = 0;
   out_7293143442238321307[240] = 0;
   out_7293143442238321307[241] = 0;
   out_7293143442238321307[242] = 0;
   out_7293143442238321307[243] = 0;
   out_7293143442238321307[244] = 0;
   out_7293143442238321307[245] = 0;
   out_7293143442238321307[246] = 0;
   out_7293143442238321307[247] = 1;
   out_7293143442238321307[248] = 0;
   out_7293143442238321307[249] = 0;
   out_7293143442238321307[250] = 0;
   out_7293143442238321307[251] = 0;
   out_7293143442238321307[252] = 0;
   out_7293143442238321307[253] = 0;
   out_7293143442238321307[254] = 0;
   out_7293143442238321307[255] = 0;
   out_7293143442238321307[256] = 0;
   out_7293143442238321307[257] = 0;
   out_7293143442238321307[258] = 0;
   out_7293143442238321307[259] = 0;
   out_7293143442238321307[260] = 0;
   out_7293143442238321307[261] = 0;
   out_7293143442238321307[262] = 0;
   out_7293143442238321307[263] = 0;
   out_7293143442238321307[264] = 0;
   out_7293143442238321307[265] = 0;
   out_7293143442238321307[266] = 1;
   out_7293143442238321307[267] = 0;
   out_7293143442238321307[268] = 0;
   out_7293143442238321307[269] = 0;
   out_7293143442238321307[270] = 0;
   out_7293143442238321307[271] = 0;
   out_7293143442238321307[272] = 0;
   out_7293143442238321307[273] = 0;
   out_7293143442238321307[274] = 0;
   out_7293143442238321307[275] = 0;
   out_7293143442238321307[276] = 0;
   out_7293143442238321307[277] = 0;
   out_7293143442238321307[278] = 0;
   out_7293143442238321307[279] = 0;
   out_7293143442238321307[280] = 0;
   out_7293143442238321307[281] = 0;
   out_7293143442238321307[282] = 0;
   out_7293143442238321307[283] = 0;
   out_7293143442238321307[284] = 0;
   out_7293143442238321307[285] = 1;
   out_7293143442238321307[286] = 0;
   out_7293143442238321307[287] = 0;
   out_7293143442238321307[288] = 0;
   out_7293143442238321307[289] = 0;
   out_7293143442238321307[290] = 0;
   out_7293143442238321307[291] = 0;
   out_7293143442238321307[292] = 0;
   out_7293143442238321307[293] = 0;
   out_7293143442238321307[294] = 0;
   out_7293143442238321307[295] = 0;
   out_7293143442238321307[296] = 0;
   out_7293143442238321307[297] = 0;
   out_7293143442238321307[298] = 0;
   out_7293143442238321307[299] = 0;
   out_7293143442238321307[300] = 0;
   out_7293143442238321307[301] = 0;
   out_7293143442238321307[302] = 0;
   out_7293143442238321307[303] = 0;
   out_7293143442238321307[304] = 1;
   out_7293143442238321307[305] = 0;
   out_7293143442238321307[306] = 0;
   out_7293143442238321307[307] = 0;
   out_7293143442238321307[308] = 0;
   out_7293143442238321307[309] = 0;
   out_7293143442238321307[310] = 0;
   out_7293143442238321307[311] = 0;
   out_7293143442238321307[312] = 0;
   out_7293143442238321307[313] = 0;
   out_7293143442238321307[314] = 0;
   out_7293143442238321307[315] = 0;
   out_7293143442238321307[316] = 0;
   out_7293143442238321307[317] = 0;
   out_7293143442238321307[318] = 0;
   out_7293143442238321307[319] = 0;
   out_7293143442238321307[320] = 0;
   out_7293143442238321307[321] = 0;
   out_7293143442238321307[322] = 0;
   out_7293143442238321307[323] = 1;
}
void h_4(double *state, double *unused, double *out_7531915516436828052) {
   out_7531915516436828052[0] = state[6] + state[9];
   out_7531915516436828052[1] = state[7] + state[10];
   out_7531915516436828052[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_763646162891917382) {
   out_763646162891917382[0] = 0;
   out_763646162891917382[1] = 0;
   out_763646162891917382[2] = 0;
   out_763646162891917382[3] = 0;
   out_763646162891917382[4] = 0;
   out_763646162891917382[5] = 0;
   out_763646162891917382[6] = 1;
   out_763646162891917382[7] = 0;
   out_763646162891917382[8] = 0;
   out_763646162891917382[9] = 1;
   out_763646162891917382[10] = 0;
   out_763646162891917382[11] = 0;
   out_763646162891917382[12] = 0;
   out_763646162891917382[13] = 0;
   out_763646162891917382[14] = 0;
   out_763646162891917382[15] = 0;
   out_763646162891917382[16] = 0;
   out_763646162891917382[17] = 0;
   out_763646162891917382[18] = 0;
   out_763646162891917382[19] = 0;
   out_763646162891917382[20] = 0;
   out_763646162891917382[21] = 0;
   out_763646162891917382[22] = 0;
   out_763646162891917382[23] = 0;
   out_763646162891917382[24] = 0;
   out_763646162891917382[25] = 1;
   out_763646162891917382[26] = 0;
   out_763646162891917382[27] = 0;
   out_763646162891917382[28] = 1;
   out_763646162891917382[29] = 0;
   out_763646162891917382[30] = 0;
   out_763646162891917382[31] = 0;
   out_763646162891917382[32] = 0;
   out_763646162891917382[33] = 0;
   out_763646162891917382[34] = 0;
   out_763646162891917382[35] = 0;
   out_763646162891917382[36] = 0;
   out_763646162891917382[37] = 0;
   out_763646162891917382[38] = 0;
   out_763646162891917382[39] = 0;
   out_763646162891917382[40] = 0;
   out_763646162891917382[41] = 0;
   out_763646162891917382[42] = 0;
   out_763646162891917382[43] = 0;
   out_763646162891917382[44] = 1;
   out_763646162891917382[45] = 0;
   out_763646162891917382[46] = 0;
   out_763646162891917382[47] = 1;
   out_763646162891917382[48] = 0;
   out_763646162891917382[49] = 0;
   out_763646162891917382[50] = 0;
   out_763646162891917382[51] = 0;
   out_763646162891917382[52] = 0;
   out_763646162891917382[53] = 0;
}
void h_10(double *state, double *unused, double *out_7923339811179670465) {
   out_7923339811179670465[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7923339811179670465[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7923339811179670465[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1840601043302156614) {
   out_1840601043302156614[0] = 0;
   out_1840601043302156614[1] = 9.8100000000000005*cos(state[1]);
   out_1840601043302156614[2] = 0;
   out_1840601043302156614[3] = 0;
   out_1840601043302156614[4] = -state[8];
   out_1840601043302156614[5] = state[7];
   out_1840601043302156614[6] = 0;
   out_1840601043302156614[7] = state[5];
   out_1840601043302156614[8] = -state[4];
   out_1840601043302156614[9] = 0;
   out_1840601043302156614[10] = 0;
   out_1840601043302156614[11] = 0;
   out_1840601043302156614[12] = 1;
   out_1840601043302156614[13] = 0;
   out_1840601043302156614[14] = 0;
   out_1840601043302156614[15] = 1;
   out_1840601043302156614[16] = 0;
   out_1840601043302156614[17] = 0;
   out_1840601043302156614[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1840601043302156614[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1840601043302156614[20] = 0;
   out_1840601043302156614[21] = state[8];
   out_1840601043302156614[22] = 0;
   out_1840601043302156614[23] = -state[6];
   out_1840601043302156614[24] = -state[5];
   out_1840601043302156614[25] = 0;
   out_1840601043302156614[26] = state[3];
   out_1840601043302156614[27] = 0;
   out_1840601043302156614[28] = 0;
   out_1840601043302156614[29] = 0;
   out_1840601043302156614[30] = 0;
   out_1840601043302156614[31] = 1;
   out_1840601043302156614[32] = 0;
   out_1840601043302156614[33] = 0;
   out_1840601043302156614[34] = 1;
   out_1840601043302156614[35] = 0;
   out_1840601043302156614[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1840601043302156614[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1840601043302156614[38] = 0;
   out_1840601043302156614[39] = -state[7];
   out_1840601043302156614[40] = state[6];
   out_1840601043302156614[41] = 0;
   out_1840601043302156614[42] = state[4];
   out_1840601043302156614[43] = -state[3];
   out_1840601043302156614[44] = 0;
   out_1840601043302156614[45] = 0;
   out_1840601043302156614[46] = 0;
   out_1840601043302156614[47] = 0;
   out_1840601043302156614[48] = 0;
   out_1840601043302156614[49] = 0;
   out_1840601043302156614[50] = 1;
   out_1840601043302156614[51] = 0;
   out_1840601043302156614[52] = 0;
   out_1840601043302156614[53] = 1;
}
void h_13(double *state, double *unused, double *out_6933364692038316482) {
   out_6933364692038316482[0] = state[3];
   out_6933364692038316482[1] = state[4];
   out_6933364692038316482[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2448627662440415419) {
   out_2448627662440415419[0] = 0;
   out_2448627662440415419[1] = 0;
   out_2448627662440415419[2] = 0;
   out_2448627662440415419[3] = 1;
   out_2448627662440415419[4] = 0;
   out_2448627662440415419[5] = 0;
   out_2448627662440415419[6] = 0;
   out_2448627662440415419[7] = 0;
   out_2448627662440415419[8] = 0;
   out_2448627662440415419[9] = 0;
   out_2448627662440415419[10] = 0;
   out_2448627662440415419[11] = 0;
   out_2448627662440415419[12] = 0;
   out_2448627662440415419[13] = 0;
   out_2448627662440415419[14] = 0;
   out_2448627662440415419[15] = 0;
   out_2448627662440415419[16] = 0;
   out_2448627662440415419[17] = 0;
   out_2448627662440415419[18] = 0;
   out_2448627662440415419[19] = 0;
   out_2448627662440415419[20] = 0;
   out_2448627662440415419[21] = 0;
   out_2448627662440415419[22] = 1;
   out_2448627662440415419[23] = 0;
   out_2448627662440415419[24] = 0;
   out_2448627662440415419[25] = 0;
   out_2448627662440415419[26] = 0;
   out_2448627662440415419[27] = 0;
   out_2448627662440415419[28] = 0;
   out_2448627662440415419[29] = 0;
   out_2448627662440415419[30] = 0;
   out_2448627662440415419[31] = 0;
   out_2448627662440415419[32] = 0;
   out_2448627662440415419[33] = 0;
   out_2448627662440415419[34] = 0;
   out_2448627662440415419[35] = 0;
   out_2448627662440415419[36] = 0;
   out_2448627662440415419[37] = 0;
   out_2448627662440415419[38] = 0;
   out_2448627662440415419[39] = 0;
   out_2448627662440415419[40] = 0;
   out_2448627662440415419[41] = 1;
   out_2448627662440415419[42] = 0;
   out_2448627662440415419[43] = 0;
   out_2448627662440415419[44] = 0;
   out_2448627662440415419[45] = 0;
   out_2448627662440415419[46] = 0;
   out_2448627662440415419[47] = 0;
   out_2448627662440415419[48] = 0;
   out_2448627662440415419[49] = 0;
   out_2448627662440415419[50] = 0;
   out_2448627662440415419[51] = 0;
   out_2448627662440415419[52] = 0;
   out_2448627662440415419[53] = 0;
}
void h_14(double *state, double *unused, double *out_5749909527628338647) {
   out_5749909527628338647[0] = state[6];
   out_5749909527628338647[1] = state[7];
   out_5749909527628338647[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3199594693447567147) {
   out_3199594693447567147[0] = 0;
   out_3199594693447567147[1] = 0;
   out_3199594693447567147[2] = 0;
   out_3199594693447567147[3] = 0;
   out_3199594693447567147[4] = 0;
   out_3199594693447567147[5] = 0;
   out_3199594693447567147[6] = 1;
   out_3199594693447567147[7] = 0;
   out_3199594693447567147[8] = 0;
   out_3199594693447567147[9] = 0;
   out_3199594693447567147[10] = 0;
   out_3199594693447567147[11] = 0;
   out_3199594693447567147[12] = 0;
   out_3199594693447567147[13] = 0;
   out_3199594693447567147[14] = 0;
   out_3199594693447567147[15] = 0;
   out_3199594693447567147[16] = 0;
   out_3199594693447567147[17] = 0;
   out_3199594693447567147[18] = 0;
   out_3199594693447567147[19] = 0;
   out_3199594693447567147[20] = 0;
   out_3199594693447567147[21] = 0;
   out_3199594693447567147[22] = 0;
   out_3199594693447567147[23] = 0;
   out_3199594693447567147[24] = 0;
   out_3199594693447567147[25] = 1;
   out_3199594693447567147[26] = 0;
   out_3199594693447567147[27] = 0;
   out_3199594693447567147[28] = 0;
   out_3199594693447567147[29] = 0;
   out_3199594693447567147[30] = 0;
   out_3199594693447567147[31] = 0;
   out_3199594693447567147[32] = 0;
   out_3199594693447567147[33] = 0;
   out_3199594693447567147[34] = 0;
   out_3199594693447567147[35] = 0;
   out_3199594693447567147[36] = 0;
   out_3199594693447567147[37] = 0;
   out_3199594693447567147[38] = 0;
   out_3199594693447567147[39] = 0;
   out_3199594693447567147[40] = 0;
   out_3199594693447567147[41] = 0;
   out_3199594693447567147[42] = 0;
   out_3199594693447567147[43] = 0;
   out_3199594693447567147[44] = 1;
   out_3199594693447567147[45] = 0;
   out_3199594693447567147[46] = 0;
   out_3199594693447567147[47] = 0;
   out_3199594693447567147[48] = 0;
   out_3199594693447567147[49] = 0;
   out_3199594693447567147[50] = 0;
   out_3199594693447567147[51] = 0;
   out_3199594693447567147[52] = 0;
   out_3199594693447567147[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7434209664407959409) {
  err_fun(nom_x, delta_x, out_7434209664407959409);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1064775178516471219) {
  inv_err_fun(nom_x, true_x, out_1064775178516471219);
}
void pose_H_mod_fun(double *state, double *out_2510575915899031871) {
  H_mod_fun(state, out_2510575915899031871);
}
void pose_f_fun(double *state, double dt, double *out_3880428141903806340) {
  f_fun(state,  dt, out_3880428141903806340);
}
void pose_F_fun(double *state, double dt, double *out_7293143442238321307) {
  F_fun(state,  dt, out_7293143442238321307);
}
void pose_h_4(double *state, double *unused, double *out_7531915516436828052) {
  h_4(state, unused, out_7531915516436828052);
}
void pose_H_4(double *state, double *unused, double *out_763646162891917382) {
  H_4(state, unused, out_763646162891917382);
}
void pose_h_10(double *state, double *unused, double *out_7923339811179670465) {
  h_10(state, unused, out_7923339811179670465);
}
void pose_H_10(double *state, double *unused, double *out_1840601043302156614) {
  H_10(state, unused, out_1840601043302156614);
}
void pose_h_13(double *state, double *unused, double *out_6933364692038316482) {
  h_13(state, unused, out_6933364692038316482);
}
void pose_H_13(double *state, double *unused, double *out_2448627662440415419) {
  H_13(state, unused, out_2448627662440415419);
}
void pose_h_14(double *state, double *unused, double *out_5749909527628338647) {
  h_14(state, unused, out_5749909527628338647);
}
void pose_H_14(double *state, double *unused, double *out_3199594693447567147) {
  H_14(state, unused, out_3199594693447567147);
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
