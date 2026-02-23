#include <math.h>
#include <stdio.h>
#include "DSPlIB.h"

#define N 8
#define PI 3.141592653589793
#define log2N 3

short W_real[N/2];
short W_imag[N/2];
short int bitrev[N/2];
const short N_medios=N >> 1;
const short N_cuartos=N>>2;


short Y_real[N],Y_imag[N];

void FFT(short *x_real, short *x_imag);
void initBitRevTable();



int main(void)
{
    short i;
    float real = 0;
    short x_real[N], x_imag[N];
    float X_real[N], X_imag[N];
    initBitRevTable();
    {

        float xf_real[N];// = {2,5,4,12,10,0,9,3};
       // float xf_imag[N] = {0, 0, 0, 0};


        for(i=0;i<N;i++){
            xf_real[i]=i;
        }





        for (i = 0; i < N; i++){
            real += xf_real[i];
        }



        for (i = 0; i < N; i++){
            xf_real[i] /= real;
        }


        fltoq15(xf_real, x_real, N);
        //fltoq15(xf_imag, x_imag, N);
    }

    {
        float aux_real[N/2];
        float aux_imag[N/2];
        for (i = 0; i < N/2; i++)
        {
            aux_real[i] =  cos(2.0f * PI * i / N);
            aux_imag[i] = -sin(2.0f * PI * i / N);
            //x_real[i]=aux[2*i];
            //x_imag[i]=aux[2*i+1];

        }
        fltoq15(aux_real, W_real, N/2);
        fltoq15(aux_imag, W_imag, N/2);
    }

    FFT(x_real, x_imag);



        q15tofl(Y_real,X_real, N);
        q15tofl(Y_imag,X_imag, N);


        for(i = 0; i < N; i++){
            X_real[i] *= real;
            X_imag[i] *= real;
        }
        printf("\nResultados de la FFT:\n");
       for (i = 0; i < N; i++)
        {
            printf("X[%d] = (%f, %f)\n", i, X_real[i], X_imag[i]);
        }


    return 0;

}


void FFT(short *x_real, short *x_imag)
{
    short i = 0;
    short ll = N>>1;
    short punto,grupo,etapa;
    long tempR,tempI;
    short x_real_1[N>>1],x_imag_1[N>>1];
    short E_real,O_real;
    short E_imag,O_imag;

    {
    short aux_real[N >> 1], aux_imag[N >> 1];
    for(i=0;i<N_medios;i++){
            x_real_1[i]=x_real[i<<1];
            x_imag_1[i]=x_real[(i<<1)+1];
            aux_real[i] = x_real_1[i];
            aux_imag[i] = x_imag_1[i];
        }


   for (i = 0; i < (N >> 1); i++){
               x_real_1[i] = aux_real[ bitrev[i] ];
               x_imag_1[i] = aux_imag[ bitrev[i] ];
         }

    }



    for(i=0;i<N_cuartos;i++){
        short aux_real=x_real_1[i<<1],aux_imag=x_imag_1[i<<1];
        x_real_1[i<<1]=aux_real+x_real_1[(i<<1)+1];
        x_imag_1[i<<1]=aux_imag+x_imag_1[(i<<1)+1];
        x_real_1[(i<<1)+1]=aux_real-x_real_1[(i<<1)+1];
        x_imag_1[(i<<1)+1]=aux_imag-x_imag_1[(i<<1)+1];

    }

    short numGrupos=N>>3;
    short numMariposas=2;


    for (etapa = 2; etapa <= log2N-1; etapa++)
    {

        ll=ll>>1;


        short *p_real = x_real_1;
        short *p_imag = x_imag_1;
        short *q_real = x_real_1 + (1 << (etapa - 1));
        short *q_imag = x_imag_1 + (1 << (etapa - 1));


        for (grupo = 0; grupo < numGrupos; grupo++ )
        {
            short *p_w_real=W_real;
            short *p_w_imag=W_imag;

            short aux_real= *p_real;
            short aux_imag= *p_imag;

            *p_real++ = aux_real + *q_real;
            *p_imag++ = aux_imag + *q_imag;
            *q_real++ = aux_real - *q_real;
            *q_imag++ = aux_imag - *q_imag;


            p_w_imag=p_w_imag + ll;
            p_w_real=p_w_real + ll;

            for (punto = 1; punto < numMariposas; punto++)
            {

                                  tempR=  (long) *p_w_real * *q_real;
                                  tempR-= (long) *p_w_imag * *q_imag;
                                  tempI = (long) *p_w_real * *q_imag;
                                  tempI+= (long) *p_w_imag * *q_real;

                                  tempR>>=15;
                                  tempI>>=15;


                short aux_real= *p_real;
                short aux_imag= *p_imag;

                *p_real++ = aux_real + (short)tempR;
                *p_imag++ = aux_imag + (short)tempI;
                *q_real++ = aux_real - (short)tempR;
                *q_imag++ = aux_imag - (short)tempI;


                p_w_imag=p_w_imag + ll;
                p_w_real=p_w_real + ll;



            }


            p_real += numMariposas;
            p_imag += numMariposas;
            q_real += numMariposas;
            q_imag += numMariposas;
        }
        numGrupos >>= 1;
        numMariposas <<= 1;

    }

        Y_real[0]=x_real_1[0]+x_imag_1[0];
        Y_imag[0]=0;
        Y_real[N_medios]=x_real_1[0]-x_imag_1[0];
        Y_imag[N_medios]=0;

        for(i=1;i<N_medios;i++){
            E_real=(x_real_1[i]+x_real_1[(N_medios)-i])>>1;
            E_imag=(x_imag_1[i]-x_imag_1[(N_medios)-i])>>1;
            O_real=(x_imag_1[i]+x_imag_1[(N_medios)-i])>>1;
            O_imag=(x_real_1[(N_medios)-i]-x_real_1[i])>>1;

            long  tempR=  (long)  W_real[i] * O_real;
                  tempR-= (long)  W_imag[i] * O_imag;
            long  tempI = (long)  W_real[i] * O_imag;
                  tempI+= (long)  W_imag[i] * O_real;

            tempR>>=15;
            tempI>>=15;

            Y_real[i]=E_real+(short)tempR;
            Y_imag[i]=E_imag+(short)tempI;
            Y_real[N-i]=Y_real[i];
            Y_imag[N-i]=-Y_imag[i];
        }

}


void initBitRevTable()
{
    short int k, i;
    short int brcont;
    short int mascara = 0x0001;


    for (k = 0; k < (N >> 1); k++)
    {
        brcont = 0;
        for (i = 0; i < (log2N - 1); i++)
            brcont |= ((k >> i) & mascara) << ((log2N - 1) - i - 1);

        bitrev[k] = brcont;
    }
}
