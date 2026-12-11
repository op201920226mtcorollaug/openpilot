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
void err_fun(double *nom_x, double *delta_x, double *out_7224502849297867492) {
   out_7224502849297867492[0] = delta_x[0] + nom_x[0];
   out_7224502849297867492[1] = delta_x[1] + nom_x[1];
   out_7224502849297867492[2] = delta_x[2] + nom_x[2];
   out_7224502849297867492[3] = delta_x[3] + nom_x[3];
   out_7224502849297867492[4] = delta_x[4] + nom_x[4];
   out_7224502849297867492[5] = delta_x[5] + nom_x[5];
   out_7224502849297867492[6] = delta_x[6] + nom_x[6];
   out_7224502849297867492[7] = delta_x[7] + nom_x[7];
   out_7224502849297867492[8] = delta_x[8] + nom_x[8];
   out_7224502849297867492[9] = delta_x[9] + nom_x[9];
   out_7224502849297867492[10] = delta_x[10] + nom_x[10];
   out_7224502849297867492[11] = delta_x[11] + nom_x[11];
   out_7224502849297867492[12] = delta_x[12] + nom_x[12];
   out_7224502849297867492[13] = delta_x[13] + nom_x[13];
   out_7224502849297867492[14] = delta_x[14] + nom_x[14];
   out_7224502849297867492[15] = delta_x[15] + nom_x[15];
   out_7224502849297867492[16] = delta_x[16] + nom_x[16];
   out_7224502849297867492[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4530678406635931139) {
   out_4530678406635931139[0] = -nom_x[0] + true_x[0];
   out_4530678406635931139[1] = -nom_x[1] + true_x[1];
   out_4530678406635931139[2] = -nom_x[2] + true_x[2];
   out_4530678406635931139[3] = -nom_x[3] + true_x[3];
   out_4530678406635931139[4] = -nom_x[4] + true_x[4];
   out_4530678406635931139[5] = -nom_x[5] + true_x[5];
   out_4530678406635931139[6] = -nom_x[6] + true_x[6];
   out_4530678406635931139[7] = -nom_x[7] + true_x[7];
   out_4530678406635931139[8] = -nom_x[8] + true_x[8];
   out_4530678406635931139[9] = -nom_x[9] + true_x[9];
   out_4530678406635931139[10] = -nom_x[10] + true_x[10];
   out_4530678406635931139[11] = -nom_x[11] + true_x[11];
   out_4530678406635931139[12] = -nom_x[12] + true_x[12];
   out_4530678406635931139[13] = -nom_x[13] + true_x[13];
   out_4530678406635931139[14] = -nom_x[14] + true_x[14];
   out_4530678406635931139[15] = -nom_x[15] + true_x[15];
   out_4530678406635931139[16] = -nom_x[16] + true_x[16];
   out_4530678406635931139[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6504306880758012862) {
   out_6504306880758012862[0] = 1.0;
   out_6504306880758012862[1] = 0.0;
   out_6504306880758012862[2] = 0.0;
   out_6504306880758012862[3] = 0.0;
   out_6504306880758012862[4] = 0.0;
   out_6504306880758012862[5] = 0.0;
   out_6504306880758012862[6] = 0.0;
   out_6504306880758012862[7] = 0.0;
   out_6504306880758012862[8] = 0.0;
   out_6504306880758012862[9] = 0.0;
   out_6504306880758012862[10] = 0.0;
   out_6504306880758012862[11] = 0.0;
   out_6504306880758012862[12] = 0.0;
   out_6504306880758012862[13] = 0.0;
   out_6504306880758012862[14] = 0.0;
   out_6504306880758012862[15] = 0.0;
   out_6504306880758012862[16] = 0.0;
   out_6504306880758012862[17] = 0.0;
   out_6504306880758012862[18] = 0.0;
   out_6504306880758012862[19] = 1.0;
   out_6504306880758012862[20] = 0.0;
   out_6504306880758012862[21] = 0.0;
   out_6504306880758012862[22] = 0.0;
   out_6504306880758012862[23] = 0.0;
   out_6504306880758012862[24] = 0.0;
   out_6504306880758012862[25] = 0.0;
   out_6504306880758012862[26] = 0.0;
   out_6504306880758012862[27] = 0.0;
   out_6504306880758012862[28] = 0.0;
   out_6504306880758012862[29] = 0.0;
   out_6504306880758012862[30] = 0.0;
   out_6504306880758012862[31] = 0.0;
   out_6504306880758012862[32] = 0.0;
   out_6504306880758012862[33] = 0.0;
   out_6504306880758012862[34] = 0.0;
   out_6504306880758012862[35] = 0.0;
   out_6504306880758012862[36] = 0.0;
   out_6504306880758012862[37] = 0.0;
   out_6504306880758012862[38] = 1.0;
   out_6504306880758012862[39] = 0.0;
   out_6504306880758012862[40] = 0.0;
   out_6504306880758012862[41] = 0.0;
   out_6504306880758012862[42] = 0.0;
   out_6504306880758012862[43] = 0.0;
   out_6504306880758012862[44] = 0.0;
   out_6504306880758012862[45] = 0.0;
   out_6504306880758012862[46] = 0.0;
   out_6504306880758012862[47] = 0.0;
   out_6504306880758012862[48] = 0.0;
   out_6504306880758012862[49] = 0.0;
   out_6504306880758012862[50] = 0.0;
   out_6504306880758012862[51] = 0.0;
   out_6504306880758012862[52] = 0.0;
   out_6504306880758012862[53] = 0.0;
   out_6504306880758012862[54] = 0.0;
   out_6504306880758012862[55] = 0.0;
   out_6504306880758012862[56] = 0.0;
   out_6504306880758012862[57] = 1.0;
   out_6504306880758012862[58] = 0.0;
   out_6504306880758012862[59] = 0.0;
   out_6504306880758012862[60] = 0.0;
   out_6504306880758012862[61] = 0.0;
   out_6504306880758012862[62] = 0.0;
   out_6504306880758012862[63] = 0.0;
   out_6504306880758012862[64] = 0.0;
   out_6504306880758012862[65] = 0.0;
   out_6504306880758012862[66] = 0.0;
   out_6504306880758012862[67] = 0.0;
   out_6504306880758012862[68] = 0.0;
   out_6504306880758012862[69] = 0.0;
   out_6504306880758012862[70] = 0.0;
   out_6504306880758012862[71] = 0.0;
   out_6504306880758012862[72] = 0.0;
   out_6504306880758012862[73] = 0.0;
   out_6504306880758012862[74] = 0.0;
   out_6504306880758012862[75] = 0.0;
   out_6504306880758012862[76] = 1.0;
   out_6504306880758012862[77] = 0.0;
   out_6504306880758012862[78] = 0.0;
   out_6504306880758012862[79] = 0.0;
   out_6504306880758012862[80] = 0.0;
   out_6504306880758012862[81] = 0.0;
   out_6504306880758012862[82] = 0.0;
   out_6504306880758012862[83] = 0.0;
   out_6504306880758012862[84] = 0.0;
   out_6504306880758012862[85] = 0.0;
   out_6504306880758012862[86] = 0.0;
   out_6504306880758012862[87] = 0.0;
   out_6504306880758012862[88] = 0.0;
   out_6504306880758012862[89] = 0.0;
   out_6504306880758012862[90] = 0.0;
   out_6504306880758012862[91] = 0.0;
   out_6504306880758012862[92] = 0.0;
   out_6504306880758012862[93] = 0.0;
   out_6504306880758012862[94] = 0.0;
   out_6504306880758012862[95] = 1.0;
   out_6504306880758012862[96] = 0.0;
   out_6504306880758012862[97] = 0.0;
   out_6504306880758012862[98] = 0.0;
   out_6504306880758012862[99] = 0.0;
   out_6504306880758012862[100] = 0.0;
   out_6504306880758012862[101] = 0.0;
   out_6504306880758012862[102] = 0.0;
   out_6504306880758012862[103] = 0.0;
   out_6504306880758012862[104] = 0.0;
   out_6504306880758012862[105] = 0.0;
   out_6504306880758012862[106] = 0.0;
   out_6504306880758012862[107] = 0.0;
   out_6504306880758012862[108] = 0.0;
   out_6504306880758012862[109] = 0.0;
   out_6504306880758012862[110] = 0.0;
   out_6504306880758012862[111] = 0.0;
   out_6504306880758012862[112] = 0.0;
   out_6504306880758012862[113] = 0.0;
   out_6504306880758012862[114] = 1.0;
   out_6504306880758012862[115] = 0.0;
   out_6504306880758012862[116] = 0.0;
   out_6504306880758012862[117] = 0.0;
   out_6504306880758012862[118] = 0.0;
   out_6504306880758012862[119] = 0.0;
   out_6504306880758012862[120] = 0.0;
   out_6504306880758012862[121] = 0.0;
   out_6504306880758012862[122] = 0.0;
   out_6504306880758012862[123] = 0.0;
   out_6504306880758012862[124] = 0.0;
   out_6504306880758012862[125] = 0.0;
   out_6504306880758012862[126] = 0.0;
   out_6504306880758012862[127] = 0.0;
   out_6504306880758012862[128] = 0.0;
   out_6504306880758012862[129] = 0.0;
   out_6504306880758012862[130] = 0.0;
   out_6504306880758012862[131] = 0.0;
   out_6504306880758012862[132] = 0.0;
   out_6504306880758012862[133] = 1.0;
   out_6504306880758012862[134] = 0.0;
   out_6504306880758012862[135] = 0.0;
   out_6504306880758012862[136] = 0.0;
   out_6504306880758012862[137] = 0.0;
   out_6504306880758012862[138] = 0.0;
   out_6504306880758012862[139] = 0.0;
   out_6504306880758012862[140] = 0.0;
   out_6504306880758012862[141] = 0.0;
   out_6504306880758012862[142] = 0.0;
   out_6504306880758012862[143] = 0.0;
   out_6504306880758012862[144] = 0.0;
   out_6504306880758012862[145] = 0.0;
   out_6504306880758012862[146] = 0.0;
   out_6504306880758012862[147] = 0.0;
   out_6504306880758012862[148] = 0.0;
   out_6504306880758012862[149] = 0.0;
   out_6504306880758012862[150] = 0.0;
   out_6504306880758012862[151] = 0.0;
   out_6504306880758012862[152] = 1.0;
   out_6504306880758012862[153] = 0.0;
   out_6504306880758012862[154] = 0.0;
   out_6504306880758012862[155] = 0.0;
   out_6504306880758012862[156] = 0.0;
   out_6504306880758012862[157] = 0.0;
   out_6504306880758012862[158] = 0.0;
   out_6504306880758012862[159] = 0.0;
   out_6504306880758012862[160] = 0.0;
   out_6504306880758012862[161] = 0.0;
   out_6504306880758012862[162] = 0.0;
   out_6504306880758012862[163] = 0.0;
   out_6504306880758012862[164] = 0.0;
   out_6504306880758012862[165] = 0.0;
   out_6504306880758012862[166] = 0.0;
   out_6504306880758012862[167] = 0.0;
   out_6504306880758012862[168] = 0.0;
   out_6504306880758012862[169] = 0.0;
   out_6504306880758012862[170] = 0.0;
   out_6504306880758012862[171] = 1.0;
   out_6504306880758012862[172] = 0.0;
   out_6504306880758012862[173] = 0.0;
   out_6504306880758012862[174] = 0.0;
   out_6504306880758012862[175] = 0.0;
   out_6504306880758012862[176] = 0.0;
   out_6504306880758012862[177] = 0.0;
   out_6504306880758012862[178] = 0.0;
   out_6504306880758012862[179] = 0.0;
   out_6504306880758012862[180] = 0.0;
   out_6504306880758012862[181] = 0.0;
   out_6504306880758012862[182] = 0.0;
   out_6504306880758012862[183] = 0.0;
   out_6504306880758012862[184] = 0.0;
   out_6504306880758012862[185] = 0.0;
   out_6504306880758012862[186] = 0.0;
   out_6504306880758012862[187] = 0.0;
   out_6504306880758012862[188] = 0.0;
   out_6504306880758012862[189] = 0.0;
   out_6504306880758012862[190] = 1.0;
   out_6504306880758012862[191] = 0.0;
   out_6504306880758012862[192] = 0.0;
   out_6504306880758012862[193] = 0.0;
   out_6504306880758012862[194] = 0.0;
   out_6504306880758012862[195] = 0.0;
   out_6504306880758012862[196] = 0.0;
   out_6504306880758012862[197] = 0.0;
   out_6504306880758012862[198] = 0.0;
   out_6504306880758012862[199] = 0.0;
   out_6504306880758012862[200] = 0.0;
   out_6504306880758012862[201] = 0.0;
   out_6504306880758012862[202] = 0.0;
   out_6504306880758012862[203] = 0.0;
   out_6504306880758012862[204] = 0.0;
   out_6504306880758012862[205] = 0.0;
   out_6504306880758012862[206] = 0.0;
   out_6504306880758012862[207] = 0.0;
   out_6504306880758012862[208] = 0.0;
   out_6504306880758012862[209] = 1.0;
   out_6504306880758012862[210] = 0.0;
   out_6504306880758012862[211] = 0.0;
   out_6504306880758012862[212] = 0.0;
   out_6504306880758012862[213] = 0.0;
   out_6504306880758012862[214] = 0.0;
   out_6504306880758012862[215] = 0.0;
   out_6504306880758012862[216] = 0.0;
   out_6504306880758012862[217] = 0.0;
   out_6504306880758012862[218] = 0.0;
   out_6504306880758012862[219] = 0.0;
   out_6504306880758012862[220] = 0.0;
   out_6504306880758012862[221] = 0.0;
   out_6504306880758012862[222] = 0.0;
   out_6504306880758012862[223] = 0.0;
   out_6504306880758012862[224] = 0.0;
   out_6504306880758012862[225] = 0.0;
   out_6504306880758012862[226] = 0.0;
   out_6504306880758012862[227] = 0.0;
   out_6504306880758012862[228] = 1.0;
   out_6504306880758012862[229] = 0.0;
   out_6504306880758012862[230] = 0.0;
   out_6504306880758012862[231] = 0.0;
   out_6504306880758012862[232] = 0.0;
   out_6504306880758012862[233] = 0.0;
   out_6504306880758012862[234] = 0.0;
   out_6504306880758012862[235] = 0.0;
   out_6504306880758012862[236] = 0.0;
   out_6504306880758012862[237] = 0.0;
   out_6504306880758012862[238] = 0.0;
   out_6504306880758012862[239] = 0.0;
   out_6504306880758012862[240] = 0.0;
   out_6504306880758012862[241] = 0.0;
   out_6504306880758012862[242] = 0.0;
   out_6504306880758012862[243] = 0.0;
   out_6504306880758012862[244] = 0.0;
   out_6504306880758012862[245] = 0.0;
   out_6504306880758012862[246] = 0.0;
   out_6504306880758012862[247] = 1.0;
   out_6504306880758012862[248] = 0.0;
   out_6504306880758012862[249] = 0.0;
   out_6504306880758012862[250] = 0.0;
   out_6504306880758012862[251] = 0.0;
   out_6504306880758012862[252] = 0.0;
   out_6504306880758012862[253] = 0.0;
   out_6504306880758012862[254] = 0.0;
   out_6504306880758012862[255] = 0.0;
   out_6504306880758012862[256] = 0.0;
   out_6504306880758012862[257] = 0.0;
   out_6504306880758012862[258] = 0.0;
   out_6504306880758012862[259] = 0.0;
   out_6504306880758012862[260] = 0.0;
   out_6504306880758012862[261] = 0.0;
   out_6504306880758012862[262] = 0.0;
   out_6504306880758012862[263] = 0.0;
   out_6504306880758012862[264] = 0.0;
   out_6504306880758012862[265] = 0.0;
   out_6504306880758012862[266] = 1.0;
   out_6504306880758012862[267] = 0.0;
   out_6504306880758012862[268] = 0.0;
   out_6504306880758012862[269] = 0.0;
   out_6504306880758012862[270] = 0.0;
   out_6504306880758012862[271] = 0.0;
   out_6504306880758012862[272] = 0.0;
   out_6504306880758012862[273] = 0.0;
   out_6504306880758012862[274] = 0.0;
   out_6504306880758012862[275] = 0.0;
   out_6504306880758012862[276] = 0.0;
   out_6504306880758012862[277] = 0.0;
   out_6504306880758012862[278] = 0.0;
   out_6504306880758012862[279] = 0.0;
   out_6504306880758012862[280] = 0.0;
   out_6504306880758012862[281] = 0.0;
   out_6504306880758012862[282] = 0.0;
   out_6504306880758012862[283] = 0.0;
   out_6504306880758012862[284] = 0.0;
   out_6504306880758012862[285] = 1.0;
   out_6504306880758012862[286] = 0.0;
   out_6504306880758012862[287] = 0.0;
   out_6504306880758012862[288] = 0.0;
   out_6504306880758012862[289] = 0.0;
   out_6504306880758012862[290] = 0.0;
   out_6504306880758012862[291] = 0.0;
   out_6504306880758012862[292] = 0.0;
   out_6504306880758012862[293] = 0.0;
   out_6504306880758012862[294] = 0.0;
   out_6504306880758012862[295] = 0.0;
   out_6504306880758012862[296] = 0.0;
   out_6504306880758012862[297] = 0.0;
   out_6504306880758012862[298] = 0.0;
   out_6504306880758012862[299] = 0.0;
   out_6504306880758012862[300] = 0.0;
   out_6504306880758012862[301] = 0.0;
   out_6504306880758012862[302] = 0.0;
   out_6504306880758012862[303] = 0.0;
   out_6504306880758012862[304] = 1.0;
   out_6504306880758012862[305] = 0.0;
   out_6504306880758012862[306] = 0.0;
   out_6504306880758012862[307] = 0.0;
   out_6504306880758012862[308] = 0.0;
   out_6504306880758012862[309] = 0.0;
   out_6504306880758012862[310] = 0.0;
   out_6504306880758012862[311] = 0.0;
   out_6504306880758012862[312] = 0.0;
   out_6504306880758012862[313] = 0.0;
   out_6504306880758012862[314] = 0.0;
   out_6504306880758012862[315] = 0.0;
   out_6504306880758012862[316] = 0.0;
   out_6504306880758012862[317] = 0.0;
   out_6504306880758012862[318] = 0.0;
   out_6504306880758012862[319] = 0.0;
   out_6504306880758012862[320] = 0.0;
   out_6504306880758012862[321] = 0.0;
   out_6504306880758012862[322] = 0.0;
   out_6504306880758012862[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2590977796569942996) {
   out_2590977796569942996[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2590977796569942996[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2590977796569942996[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2590977796569942996[3] = dt*state[12] + state[3];
   out_2590977796569942996[4] = dt*state[13] + state[4];
   out_2590977796569942996[5] = dt*state[14] + state[5];
   out_2590977796569942996[6] = state[6];
   out_2590977796569942996[7] = state[7];
   out_2590977796569942996[8] = state[8];
   out_2590977796569942996[9] = state[9];
   out_2590977796569942996[10] = state[10];
   out_2590977796569942996[11] = state[11];
   out_2590977796569942996[12] = state[12];
   out_2590977796569942996[13] = state[13];
   out_2590977796569942996[14] = state[14];
   out_2590977796569942996[15] = state[15];
   out_2590977796569942996[16] = state[16];
   out_2590977796569942996[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6122932122803042369) {
   out_6122932122803042369[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6122932122803042369[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6122932122803042369[2] = 0;
   out_6122932122803042369[3] = 0;
   out_6122932122803042369[4] = 0;
   out_6122932122803042369[5] = 0;
   out_6122932122803042369[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6122932122803042369[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6122932122803042369[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6122932122803042369[9] = 0;
   out_6122932122803042369[10] = 0;
   out_6122932122803042369[11] = 0;
   out_6122932122803042369[12] = 0;
   out_6122932122803042369[13] = 0;
   out_6122932122803042369[14] = 0;
   out_6122932122803042369[15] = 0;
   out_6122932122803042369[16] = 0;
   out_6122932122803042369[17] = 0;
   out_6122932122803042369[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6122932122803042369[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6122932122803042369[20] = 0;
   out_6122932122803042369[21] = 0;
   out_6122932122803042369[22] = 0;
   out_6122932122803042369[23] = 0;
   out_6122932122803042369[24] = 0;
   out_6122932122803042369[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6122932122803042369[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6122932122803042369[27] = 0;
   out_6122932122803042369[28] = 0;
   out_6122932122803042369[29] = 0;
   out_6122932122803042369[30] = 0;
   out_6122932122803042369[31] = 0;
   out_6122932122803042369[32] = 0;
   out_6122932122803042369[33] = 0;
   out_6122932122803042369[34] = 0;
   out_6122932122803042369[35] = 0;
   out_6122932122803042369[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6122932122803042369[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6122932122803042369[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6122932122803042369[39] = 0;
   out_6122932122803042369[40] = 0;
   out_6122932122803042369[41] = 0;
   out_6122932122803042369[42] = 0;
   out_6122932122803042369[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6122932122803042369[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6122932122803042369[45] = 0;
   out_6122932122803042369[46] = 0;
   out_6122932122803042369[47] = 0;
   out_6122932122803042369[48] = 0;
   out_6122932122803042369[49] = 0;
   out_6122932122803042369[50] = 0;
   out_6122932122803042369[51] = 0;
   out_6122932122803042369[52] = 0;
   out_6122932122803042369[53] = 0;
   out_6122932122803042369[54] = 0;
   out_6122932122803042369[55] = 0;
   out_6122932122803042369[56] = 0;
   out_6122932122803042369[57] = 1;
   out_6122932122803042369[58] = 0;
   out_6122932122803042369[59] = 0;
   out_6122932122803042369[60] = 0;
   out_6122932122803042369[61] = 0;
   out_6122932122803042369[62] = 0;
   out_6122932122803042369[63] = 0;
   out_6122932122803042369[64] = 0;
   out_6122932122803042369[65] = 0;
   out_6122932122803042369[66] = dt;
   out_6122932122803042369[67] = 0;
   out_6122932122803042369[68] = 0;
   out_6122932122803042369[69] = 0;
   out_6122932122803042369[70] = 0;
   out_6122932122803042369[71] = 0;
   out_6122932122803042369[72] = 0;
   out_6122932122803042369[73] = 0;
   out_6122932122803042369[74] = 0;
   out_6122932122803042369[75] = 0;
   out_6122932122803042369[76] = 1;
   out_6122932122803042369[77] = 0;
   out_6122932122803042369[78] = 0;
   out_6122932122803042369[79] = 0;
   out_6122932122803042369[80] = 0;
   out_6122932122803042369[81] = 0;
   out_6122932122803042369[82] = 0;
   out_6122932122803042369[83] = 0;
   out_6122932122803042369[84] = 0;
   out_6122932122803042369[85] = dt;
   out_6122932122803042369[86] = 0;
   out_6122932122803042369[87] = 0;
   out_6122932122803042369[88] = 0;
   out_6122932122803042369[89] = 0;
   out_6122932122803042369[90] = 0;
   out_6122932122803042369[91] = 0;
   out_6122932122803042369[92] = 0;
   out_6122932122803042369[93] = 0;
   out_6122932122803042369[94] = 0;
   out_6122932122803042369[95] = 1;
   out_6122932122803042369[96] = 0;
   out_6122932122803042369[97] = 0;
   out_6122932122803042369[98] = 0;
   out_6122932122803042369[99] = 0;
   out_6122932122803042369[100] = 0;
   out_6122932122803042369[101] = 0;
   out_6122932122803042369[102] = 0;
   out_6122932122803042369[103] = 0;
   out_6122932122803042369[104] = dt;
   out_6122932122803042369[105] = 0;
   out_6122932122803042369[106] = 0;
   out_6122932122803042369[107] = 0;
   out_6122932122803042369[108] = 0;
   out_6122932122803042369[109] = 0;
   out_6122932122803042369[110] = 0;
   out_6122932122803042369[111] = 0;
   out_6122932122803042369[112] = 0;
   out_6122932122803042369[113] = 0;
   out_6122932122803042369[114] = 1;
   out_6122932122803042369[115] = 0;
   out_6122932122803042369[116] = 0;
   out_6122932122803042369[117] = 0;
   out_6122932122803042369[118] = 0;
   out_6122932122803042369[119] = 0;
   out_6122932122803042369[120] = 0;
   out_6122932122803042369[121] = 0;
   out_6122932122803042369[122] = 0;
   out_6122932122803042369[123] = 0;
   out_6122932122803042369[124] = 0;
   out_6122932122803042369[125] = 0;
   out_6122932122803042369[126] = 0;
   out_6122932122803042369[127] = 0;
   out_6122932122803042369[128] = 0;
   out_6122932122803042369[129] = 0;
   out_6122932122803042369[130] = 0;
   out_6122932122803042369[131] = 0;
   out_6122932122803042369[132] = 0;
   out_6122932122803042369[133] = 1;
   out_6122932122803042369[134] = 0;
   out_6122932122803042369[135] = 0;
   out_6122932122803042369[136] = 0;
   out_6122932122803042369[137] = 0;
   out_6122932122803042369[138] = 0;
   out_6122932122803042369[139] = 0;
   out_6122932122803042369[140] = 0;
   out_6122932122803042369[141] = 0;
   out_6122932122803042369[142] = 0;
   out_6122932122803042369[143] = 0;
   out_6122932122803042369[144] = 0;
   out_6122932122803042369[145] = 0;
   out_6122932122803042369[146] = 0;
   out_6122932122803042369[147] = 0;
   out_6122932122803042369[148] = 0;
   out_6122932122803042369[149] = 0;
   out_6122932122803042369[150] = 0;
   out_6122932122803042369[151] = 0;
   out_6122932122803042369[152] = 1;
   out_6122932122803042369[153] = 0;
   out_6122932122803042369[154] = 0;
   out_6122932122803042369[155] = 0;
   out_6122932122803042369[156] = 0;
   out_6122932122803042369[157] = 0;
   out_6122932122803042369[158] = 0;
   out_6122932122803042369[159] = 0;
   out_6122932122803042369[160] = 0;
   out_6122932122803042369[161] = 0;
   out_6122932122803042369[162] = 0;
   out_6122932122803042369[163] = 0;
   out_6122932122803042369[164] = 0;
   out_6122932122803042369[165] = 0;
   out_6122932122803042369[166] = 0;
   out_6122932122803042369[167] = 0;
   out_6122932122803042369[168] = 0;
   out_6122932122803042369[169] = 0;
   out_6122932122803042369[170] = 0;
   out_6122932122803042369[171] = 1;
   out_6122932122803042369[172] = 0;
   out_6122932122803042369[173] = 0;
   out_6122932122803042369[174] = 0;
   out_6122932122803042369[175] = 0;
   out_6122932122803042369[176] = 0;
   out_6122932122803042369[177] = 0;
   out_6122932122803042369[178] = 0;
   out_6122932122803042369[179] = 0;
   out_6122932122803042369[180] = 0;
   out_6122932122803042369[181] = 0;
   out_6122932122803042369[182] = 0;
   out_6122932122803042369[183] = 0;
   out_6122932122803042369[184] = 0;
   out_6122932122803042369[185] = 0;
   out_6122932122803042369[186] = 0;
   out_6122932122803042369[187] = 0;
   out_6122932122803042369[188] = 0;
   out_6122932122803042369[189] = 0;
   out_6122932122803042369[190] = 1;
   out_6122932122803042369[191] = 0;
   out_6122932122803042369[192] = 0;
   out_6122932122803042369[193] = 0;
   out_6122932122803042369[194] = 0;
   out_6122932122803042369[195] = 0;
   out_6122932122803042369[196] = 0;
   out_6122932122803042369[197] = 0;
   out_6122932122803042369[198] = 0;
   out_6122932122803042369[199] = 0;
   out_6122932122803042369[200] = 0;
   out_6122932122803042369[201] = 0;
   out_6122932122803042369[202] = 0;
   out_6122932122803042369[203] = 0;
   out_6122932122803042369[204] = 0;
   out_6122932122803042369[205] = 0;
   out_6122932122803042369[206] = 0;
   out_6122932122803042369[207] = 0;
   out_6122932122803042369[208] = 0;
   out_6122932122803042369[209] = 1;
   out_6122932122803042369[210] = 0;
   out_6122932122803042369[211] = 0;
   out_6122932122803042369[212] = 0;
   out_6122932122803042369[213] = 0;
   out_6122932122803042369[214] = 0;
   out_6122932122803042369[215] = 0;
   out_6122932122803042369[216] = 0;
   out_6122932122803042369[217] = 0;
   out_6122932122803042369[218] = 0;
   out_6122932122803042369[219] = 0;
   out_6122932122803042369[220] = 0;
   out_6122932122803042369[221] = 0;
   out_6122932122803042369[222] = 0;
   out_6122932122803042369[223] = 0;
   out_6122932122803042369[224] = 0;
   out_6122932122803042369[225] = 0;
   out_6122932122803042369[226] = 0;
   out_6122932122803042369[227] = 0;
   out_6122932122803042369[228] = 1;
   out_6122932122803042369[229] = 0;
   out_6122932122803042369[230] = 0;
   out_6122932122803042369[231] = 0;
   out_6122932122803042369[232] = 0;
   out_6122932122803042369[233] = 0;
   out_6122932122803042369[234] = 0;
   out_6122932122803042369[235] = 0;
   out_6122932122803042369[236] = 0;
   out_6122932122803042369[237] = 0;
   out_6122932122803042369[238] = 0;
   out_6122932122803042369[239] = 0;
   out_6122932122803042369[240] = 0;
   out_6122932122803042369[241] = 0;
   out_6122932122803042369[242] = 0;
   out_6122932122803042369[243] = 0;
   out_6122932122803042369[244] = 0;
   out_6122932122803042369[245] = 0;
   out_6122932122803042369[246] = 0;
   out_6122932122803042369[247] = 1;
   out_6122932122803042369[248] = 0;
   out_6122932122803042369[249] = 0;
   out_6122932122803042369[250] = 0;
   out_6122932122803042369[251] = 0;
   out_6122932122803042369[252] = 0;
   out_6122932122803042369[253] = 0;
   out_6122932122803042369[254] = 0;
   out_6122932122803042369[255] = 0;
   out_6122932122803042369[256] = 0;
   out_6122932122803042369[257] = 0;
   out_6122932122803042369[258] = 0;
   out_6122932122803042369[259] = 0;
   out_6122932122803042369[260] = 0;
   out_6122932122803042369[261] = 0;
   out_6122932122803042369[262] = 0;
   out_6122932122803042369[263] = 0;
   out_6122932122803042369[264] = 0;
   out_6122932122803042369[265] = 0;
   out_6122932122803042369[266] = 1;
   out_6122932122803042369[267] = 0;
   out_6122932122803042369[268] = 0;
   out_6122932122803042369[269] = 0;
   out_6122932122803042369[270] = 0;
   out_6122932122803042369[271] = 0;
   out_6122932122803042369[272] = 0;
   out_6122932122803042369[273] = 0;
   out_6122932122803042369[274] = 0;
   out_6122932122803042369[275] = 0;
   out_6122932122803042369[276] = 0;
   out_6122932122803042369[277] = 0;
   out_6122932122803042369[278] = 0;
   out_6122932122803042369[279] = 0;
   out_6122932122803042369[280] = 0;
   out_6122932122803042369[281] = 0;
   out_6122932122803042369[282] = 0;
   out_6122932122803042369[283] = 0;
   out_6122932122803042369[284] = 0;
   out_6122932122803042369[285] = 1;
   out_6122932122803042369[286] = 0;
   out_6122932122803042369[287] = 0;
   out_6122932122803042369[288] = 0;
   out_6122932122803042369[289] = 0;
   out_6122932122803042369[290] = 0;
   out_6122932122803042369[291] = 0;
   out_6122932122803042369[292] = 0;
   out_6122932122803042369[293] = 0;
   out_6122932122803042369[294] = 0;
   out_6122932122803042369[295] = 0;
   out_6122932122803042369[296] = 0;
   out_6122932122803042369[297] = 0;
   out_6122932122803042369[298] = 0;
   out_6122932122803042369[299] = 0;
   out_6122932122803042369[300] = 0;
   out_6122932122803042369[301] = 0;
   out_6122932122803042369[302] = 0;
   out_6122932122803042369[303] = 0;
   out_6122932122803042369[304] = 1;
   out_6122932122803042369[305] = 0;
   out_6122932122803042369[306] = 0;
   out_6122932122803042369[307] = 0;
   out_6122932122803042369[308] = 0;
   out_6122932122803042369[309] = 0;
   out_6122932122803042369[310] = 0;
   out_6122932122803042369[311] = 0;
   out_6122932122803042369[312] = 0;
   out_6122932122803042369[313] = 0;
   out_6122932122803042369[314] = 0;
   out_6122932122803042369[315] = 0;
   out_6122932122803042369[316] = 0;
   out_6122932122803042369[317] = 0;
   out_6122932122803042369[318] = 0;
   out_6122932122803042369[319] = 0;
   out_6122932122803042369[320] = 0;
   out_6122932122803042369[321] = 0;
   out_6122932122803042369[322] = 0;
   out_6122932122803042369[323] = 1;
}
void h_4(double *state, double *unused, double *out_8457379684745875646) {
   out_8457379684745875646[0] = state[6] + state[9];
   out_8457379684745875646[1] = state[7] + state[10];
   out_8457379684745875646[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1400281856090650716) {
   out_1400281856090650716[0] = 0;
   out_1400281856090650716[1] = 0;
   out_1400281856090650716[2] = 0;
   out_1400281856090650716[3] = 0;
   out_1400281856090650716[4] = 0;
   out_1400281856090650716[5] = 0;
   out_1400281856090650716[6] = 1;
   out_1400281856090650716[7] = 0;
   out_1400281856090650716[8] = 0;
   out_1400281856090650716[9] = 1;
   out_1400281856090650716[10] = 0;
   out_1400281856090650716[11] = 0;
   out_1400281856090650716[12] = 0;
   out_1400281856090650716[13] = 0;
   out_1400281856090650716[14] = 0;
   out_1400281856090650716[15] = 0;
   out_1400281856090650716[16] = 0;
   out_1400281856090650716[17] = 0;
   out_1400281856090650716[18] = 0;
   out_1400281856090650716[19] = 0;
   out_1400281856090650716[20] = 0;
   out_1400281856090650716[21] = 0;
   out_1400281856090650716[22] = 0;
   out_1400281856090650716[23] = 0;
   out_1400281856090650716[24] = 0;
   out_1400281856090650716[25] = 1;
   out_1400281856090650716[26] = 0;
   out_1400281856090650716[27] = 0;
   out_1400281856090650716[28] = 1;
   out_1400281856090650716[29] = 0;
   out_1400281856090650716[30] = 0;
   out_1400281856090650716[31] = 0;
   out_1400281856090650716[32] = 0;
   out_1400281856090650716[33] = 0;
   out_1400281856090650716[34] = 0;
   out_1400281856090650716[35] = 0;
   out_1400281856090650716[36] = 0;
   out_1400281856090650716[37] = 0;
   out_1400281856090650716[38] = 0;
   out_1400281856090650716[39] = 0;
   out_1400281856090650716[40] = 0;
   out_1400281856090650716[41] = 0;
   out_1400281856090650716[42] = 0;
   out_1400281856090650716[43] = 0;
   out_1400281856090650716[44] = 1;
   out_1400281856090650716[45] = 0;
   out_1400281856090650716[46] = 0;
   out_1400281856090650716[47] = 1;
   out_1400281856090650716[48] = 0;
   out_1400281856090650716[49] = 0;
   out_1400281856090650716[50] = 0;
   out_1400281856090650716[51] = 0;
   out_1400281856090650716[52] = 0;
   out_1400281856090650716[53] = 0;
}
void h_10(double *state, double *unused, double *out_7322601410928521149) {
   out_7322601410928521149[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7322601410928521149[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7322601410928521149[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4872514062841636800) {
   out_4872514062841636800[0] = 0;
   out_4872514062841636800[1] = 9.8100000000000005*cos(state[1]);
   out_4872514062841636800[2] = 0;
   out_4872514062841636800[3] = 0;
   out_4872514062841636800[4] = -state[8];
   out_4872514062841636800[5] = state[7];
   out_4872514062841636800[6] = 0;
   out_4872514062841636800[7] = state[5];
   out_4872514062841636800[8] = -state[4];
   out_4872514062841636800[9] = 0;
   out_4872514062841636800[10] = 0;
   out_4872514062841636800[11] = 0;
   out_4872514062841636800[12] = 1;
   out_4872514062841636800[13] = 0;
   out_4872514062841636800[14] = 0;
   out_4872514062841636800[15] = 1;
   out_4872514062841636800[16] = 0;
   out_4872514062841636800[17] = 0;
   out_4872514062841636800[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4872514062841636800[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4872514062841636800[20] = 0;
   out_4872514062841636800[21] = state[8];
   out_4872514062841636800[22] = 0;
   out_4872514062841636800[23] = -state[6];
   out_4872514062841636800[24] = -state[5];
   out_4872514062841636800[25] = 0;
   out_4872514062841636800[26] = state[3];
   out_4872514062841636800[27] = 0;
   out_4872514062841636800[28] = 0;
   out_4872514062841636800[29] = 0;
   out_4872514062841636800[30] = 0;
   out_4872514062841636800[31] = 1;
   out_4872514062841636800[32] = 0;
   out_4872514062841636800[33] = 0;
   out_4872514062841636800[34] = 1;
   out_4872514062841636800[35] = 0;
   out_4872514062841636800[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4872514062841636800[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4872514062841636800[38] = 0;
   out_4872514062841636800[39] = -state[7];
   out_4872514062841636800[40] = state[6];
   out_4872514062841636800[41] = 0;
   out_4872514062841636800[42] = state[4];
   out_4872514062841636800[43] = -state[3];
   out_4872514062841636800[44] = 0;
   out_4872514062841636800[45] = 0;
   out_4872514062841636800[46] = 0;
   out_4872514062841636800[47] = 0;
   out_4872514062841636800[48] = 0;
   out_4872514062841636800[49] = 0;
   out_4872514062841636800[50] = 1;
   out_4872514062841636800[51] = 0;
   out_4872514062841636800[52] = 0;
   out_4872514062841636800[53] = 1;
}
void h_13(double *state, double *unused, double *out_8979662613567168458) {
   out_8979662613567168458[0] = state[3];
   out_8979662613567168458[1] = state[4];
   out_8979662613567168458[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6210349352226050213) {
   out_6210349352226050213[0] = 0;
   out_6210349352226050213[1] = 0;
   out_6210349352226050213[2] = 0;
   out_6210349352226050213[3] = 1;
   out_6210349352226050213[4] = 0;
   out_6210349352226050213[5] = 0;
   out_6210349352226050213[6] = 0;
   out_6210349352226050213[7] = 0;
   out_6210349352226050213[8] = 0;
   out_6210349352226050213[9] = 0;
   out_6210349352226050213[10] = 0;
   out_6210349352226050213[11] = 0;
   out_6210349352226050213[12] = 0;
   out_6210349352226050213[13] = 0;
   out_6210349352226050213[14] = 0;
   out_6210349352226050213[15] = 0;
   out_6210349352226050213[16] = 0;
   out_6210349352226050213[17] = 0;
   out_6210349352226050213[18] = 0;
   out_6210349352226050213[19] = 0;
   out_6210349352226050213[20] = 0;
   out_6210349352226050213[21] = 0;
   out_6210349352226050213[22] = 1;
   out_6210349352226050213[23] = 0;
   out_6210349352226050213[24] = 0;
   out_6210349352226050213[25] = 0;
   out_6210349352226050213[26] = 0;
   out_6210349352226050213[27] = 0;
   out_6210349352226050213[28] = 0;
   out_6210349352226050213[29] = 0;
   out_6210349352226050213[30] = 0;
   out_6210349352226050213[31] = 0;
   out_6210349352226050213[32] = 0;
   out_6210349352226050213[33] = 0;
   out_6210349352226050213[34] = 0;
   out_6210349352226050213[35] = 0;
   out_6210349352226050213[36] = 0;
   out_6210349352226050213[37] = 0;
   out_6210349352226050213[38] = 0;
   out_6210349352226050213[39] = 0;
   out_6210349352226050213[40] = 0;
   out_6210349352226050213[41] = 1;
   out_6210349352226050213[42] = 0;
   out_6210349352226050213[43] = 0;
   out_6210349352226050213[44] = 0;
   out_6210349352226050213[45] = 0;
   out_6210349352226050213[46] = 0;
   out_6210349352226050213[47] = 0;
   out_6210349352226050213[48] = 0;
   out_6210349352226050213[49] = 0;
   out_6210349352226050213[50] = 0;
   out_6210349352226050213[51] = 0;
   out_6210349352226050213[52] = 0;
   out_6210349352226050213[53] = 0;
}
void h_14(double *state, double *unused, double *out_5085994942928728035) {
   out_5085994942928728035[0] = state[6];
   out_5085994942928728035[1] = state[7];
   out_5085994942928728035[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4483070288386023012) {
   out_4483070288386023012[0] = 0;
   out_4483070288386023012[1] = 0;
   out_4483070288386023012[2] = 0;
   out_4483070288386023012[3] = 0;
   out_4483070288386023012[4] = 0;
   out_4483070288386023012[5] = 0;
   out_4483070288386023012[6] = 1;
   out_4483070288386023012[7] = 0;
   out_4483070288386023012[8] = 0;
   out_4483070288386023012[9] = 0;
   out_4483070288386023012[10] = 0;
   out_4483070288386023012[11] = 0;
   out_4483070288386023012[12] = 0;
   out_4483070288386023012[13] = 0;
   out_4483070288386023012[14] = 0;
   out_4483070288386023012[15] = 0;
   out_4483070288386023012[16] = 0;
   out_4483070288386023012[17] = 0;
   out_4483070288386023012[18] = 0;
   out_4483070288386023012[19] = 0;
   out_4483070288386023012[20] = 0;
   out_4483070288386023012[21] = 0;
   out_4483070288386023012[22] = 0;
   out_4483070288386023012[23] = 0;
   out_4483070288386023012[24] = 0;
   out_4483070288386023012[25] = 1;
   out_4483070288386023012[26] = 0;
   out_4483070288386023012[27] = 0;
   out_4483070288386023012[28] = 0;
   out_4483070288386023012[29] = 0;
   out_4483070288386023012[30] = 0;
   out_4483070288386023012[31] = 0;
   out_4483070288386023012[32] = 0;
   out_4483070288386023012[33] = 0;
   out_4483070288386023012[34] = 0;
   out_4483070288386023012[35] = 0;
   out_4483070288386023012[36] = 0;
   out_4483070288386023012[37] = 0;
   out_4483070288386023012[38] = 0;
   out_4483070288386023012[39] = 0;
   out_4483070288386023012[40] = 0;
   out_4483070288386023012[41] = 0;
   out_4483070288386023012[42] = 0;
   out_4483070288386023012[43] = 0;
   out_4483070288386023012[44] = 1;
   out_4483070288386023012[45] = 0;
   out_4483070288386023012[46] = 0;
   out_4483070288386023012[47] = 0;
   out_4483070288386023012[48] = 0;
   out_4483070288386023012[49] = 0;
   out_4483070288386023012[50] = 0;
   out_4483070288386023012[51] = 0;
   out_4483070288386023012[52] = 0;
   out_4483070288386023012[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7224502849297867492) {
  err_fun(nom_x, delta_x, out_7224502849297867492);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4530678406635931139) {
  inv_err_fun(nom_x, true_x, out_4530678406635931139);
}
void pose_H_mod_fun(double *state, double *out_6504306880758012862) {
  H_mod_fun(state, out_6504306880758012862);
}
void pose_f_fun(double *state, double dt, double *out_2590977796569942996) {
  f_fun(state,  dt, out_2590977796569942996);
}
void pose_F_fun(double *state, double dt, double *out_6122932122803042369) {
  F_fun(state,  dt, out_6122932122803042369);
}
void pose_h_4(double *state, double *unused, double *out_8457379684745875646) {
  h_4(state, unused, out_8457379684745875646);
}
void pose_H_4(double *state, double *unused, double *out_1400281856090650716) {
  H_4(state, unused, out_1400281856090650716);
}
void pose_h_10(double *state, double *unused, double *out_7322601410928521149) {
  h_10(state, unused, out_7322601410928521149);
}
void pose_H_10(double *state, double *unused, double *out_4872514062841636800) {
  H_10(state, unused, out_4872514062841636800);
}
void pose_h_13(double *state, double *unused, double *out_8979662613567168458) {
  h_13(state, unused, out_8979662613567168458);
}
void pose_H_13(double *state, double *unused, double *out_6210349352226050213) {
  H_13(state, unused, out_6210349352226050213);
}
void pose_h_14(double *state, double *unused, double *out_5085994942928728035) {
  h_14(state, unused, out_5085994942928728035);
}
void pose_H_14(double *state, double *unused, double *out_4483070288386023012) {
  H_14(state, unused, out_4483070288386023012);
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
