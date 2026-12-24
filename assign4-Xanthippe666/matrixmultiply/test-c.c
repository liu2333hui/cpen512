#include <stdio.h>
#include "vbx.h"



//#define CPU_CHECK
//#define PRINT_CHECK
//const int num_elements=2048;

//#define V1
//#define V2
//#define V3


void summarizeStats(struct simulator_statistics* stats){
	return;
/*
	unsigned int* instruction_count = stats->instruction_count;
	unsigned* as_array = stats->instruction_cycles.as_array;
	
	int total = 0;
	for(int i = 0; i < MAX_INSTR_VAL+1; i++){
		total += *(instruction_count+i);
	}


	printf("******TOTAL INSTRUCTION =  %d\n",total);

	for(int j =0 ; j < MAX_VEC_LANE; j++){
		int total_per_lane = 0;
		for(int i = 0; i < MAX_INSTR_VAL+1; i++){
			total_per_lane += *(as_array+i*MAX_VEC_LANE+j);
		}
		printf("******TOTAL INS PER LANE(%d) = %d\n", j, total_per_lane);

	}

	return;
*/
}
/*
void printVectorFloat(vbx_word_t* c, int num_elements){
	printf( "%f", c[0] );
	int i;
	for( i=1; i<num_elements; i++ ) {
		printf( ",%f", c[i] );
	}
	printf( "\n" );

}
*/

//void printMatrixInt(vbx_
void printMatrixInt(vbx_word_t* c, int num_elements){
	//printf( "%8d", c[0] );
	int i;
	for( i=0; i<num_elements; i++ ) {
		for(int j =0 ; j < num_elements; j++){
		printf( ",%8d", c[j*num_elements+i] );
	}
		printf("\n");
	}
	printf( "~~~~~\n" );
}


void printMatrix(int* c , int num_elements){
	printMatrixInt((vbx_word_t*) c, num_elements);
}


void printVectorInt(vbx_word_t* c, int num_elements){
	printf( "%8d", c[0] );
	int i;
	for( i=1; i<num_elements; i++ ) {
		printf( ",%8d", c[i] );
	}
	printf( "\n" );

}




void mm_cpu(int num_elements){

#ifdef CPU_CHECK
	//0. real
	int* real_a = (int*) malloc(sizeof(int) * num_elements*num_elements);	
	int* real_b = (int*) malloc(sizeof(int)*num_elements*num_elements);
	int* real_c = (int*) malloc(sizeof(int)*num_elements*num_elements);

	for(int j =0 ; j < num_elements; j++){
		for(int i =0 ; i < num_elements;i++){
			real_a[j*num_elements + i] = j*j+i;
			real_b[j*num_elements + i] = j+i;
		}
	}

	for(int i = 0; i < num_elements; i++){
		for(int j = 0; j < num_elements; j++){
			for(int k = 0 ; k < num_elements; k++){
				real_c[j*num_elements+i] += real_a[j*num_elements+k]*real_b[k*num_elements+i];
			}	
		}
	}
	printf("~~~~~~~~~~~~~~~~~~~~~~CPU_CHECK~~~~~~~~~~~~~~~~~\n");
	printMatrix(real_a, num_elements);
	printMatrix(real_b, num_elements);
	printMatrix(real_c, num_elements);
	free(real_a);
	free(real_b);
	free(real_c);
#endif

}


void mm_v3_1(int num_elements){
	// 1. time
	struct simulator_statistics stats = vbxsim_get_stats();
	//stats.reset_cycle_counts();	
	summarizeStats(&stats);



	//Allocate vectors in scratchpad
	vbx_word_t* a = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );
	vbx_word_t* b = vbx_sp_malloc(num_elements*num_elements*sizeof(vbx_word_t) );
	//vbx_word_t* b_orig = vbx_sp_malloc(num_elements*num_elements*sizeof(vbx_word_t));
	vbx_word_t* c = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );

        //1.init
	vbx_set_vl(num_elements);
	for(int j = 0; j < num_elements;j++){
		vbx(SEW, VADD,j*num_elements+a, j*j, 0);	
		vbx(SEW, VADD, j*num_elements+b, j, 0);
	for(int k = 0; k < num_elements; k++){
		//vbx(SEW, VADD,j*num_elements*num_elements+ k*num_elements+b, j, 0);
		//vbx(SEW, VADD, k*num_elements*num_elements+j*num_elements+a, j*j, 0);
	}
	}

	//2. multiply (note, b is transposed)
	//vbx_set_vl(num_elements,num_elements);
	//vbx_set_2D(num_elements*4, num_elements*4, num_elements*4);	

	vbx_set_vl(num_elements, num_elements, num_elements);
	vbx_set_2D(4*num_elements, 4*num_elements, 0);
	//vbx_set_3D(depth, incDest3, inSrcA3, inSrcB3)
	vbx_set_3D(4*num_elements, 0, 4*num_elements);
	
	
	for(int i =0 ; i < num_elements; i++){
		for(int j =0 ; j < num_elements;j++){	
			//vbx_acc(VVW, VMUL, c+i*num_elements+j, i*num_elements+a, j*num_elements+b);
		}
	}


	int row = 7;
	for(int k = 0; k < num_elements; k++){
		//vbx_acc(VVW, VMUL, c+k, a, k*num_elements*num_elements+b);
	}

	//vbx_acc(VVW, VMUL, c, a, b);

	vbx_acc(VVW, VMUL, c, a, b);

	/*
		VV,SV,VE,SE,VS                     , SCALAR, VECTOR, ENUMERATE
		W,H,B? WWW, HHH, BBB, WHB
		S,U? SSS, UUU,SUS,USS,SSU	
	*/

	/*


		VADD, VADDC, VSUB, VSUBB, VMUL, VMULLO
		VSHL, VMULHI, VSHR, VADDFXP? VSUBFXP, VMULFXP
		VSLT, VSGT, VMOV, VCMV_?
		VAND, VXOR, VOR, VABSDIFF
		vbx_dma_to_vector()?

	*/

	//vbx_word_t * vdest, *srcA, *srcB;


	
//////////////////////////////////////////////////////////////////////////////
	//wait for all vector instructions to finish
	vbx_sync();

	// 2. time
	//vbxsim_print_stats();
	//stats.reset_cycle_count();
	vbxsim_print_stats_extended();
	summarizeStats(&stats);

	//print out vector c
#ifdef PRINT_CHECK
	printMatrixInt(a, num_elements);
	printMatrixInt(a+num_elements*num_elements,num_elements);
	//printMatrixInt(b, num_elements);
	printMatrixInt(b+num_elements*num_elements, num_elements);
	printMatrixInt(c, num_elements);
	printMatrixInt(c + num_elements*num_elements, num_elements);
	//printVectorInt(c, num_elements);
	//printVectorInt(sum, 1);	
#endif

	mm_cpu(num_elements);
}




void mm_v2_1(int num_elements){
	// 1. time
	struct simulator_statistics stats = vbxsim_get_stats();
	//stats.reset_cycle_counts();	
	summarizeStats(&stats);



////////////////////////////////////////////////////////////////////
	//Allocate vectors in scratchpad
	vbx_word_t* a = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );
	vbx_word_t* b = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );
	//vbx_word_t* b_orig = vbx_sp_malloc(num_elements*num_elements*sizeof(vbx_word_t));
	vbx_word_t* c = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );

	//vbx_set_vl(num_elements, num_elements);
	//vbx_set_2D(num_elements*4, num_elements*4, num_elements*4);



	//vbx_word_t* sum = vbx_sp_malloc(1*sizeof(vbx_word_t));

	//Set vector length, then compute 4*[1,2,3,...,10]
	//vbx_set_vl(num_elements);


        //1.init
	vbx_set_vl(num_elements);
	for(int j = 0; j < num_elements;j++){
		vbx(SEW, VADD,j*num_elements+a, j*j, 0);	
		vbx(SEW, VADD, j*num_elements+b, j, 0);
	for(int k = 0; k < num_elements; k++){
		//vbx(SEW, VADD,j*num_elements*num_elements+ k*num_elements+b, j, 0);
	}
	}
	//2. multiply (note, b is transposed)
	vbx_set_vl(num_elements,num_elements);
	vbx_set_2D(num_elements*4, num_elements*4, 0);	
	for(int i =0 ; i < num_elements; i++){
		for(int j =0 ; j < num_elements;j++){	
			//vbx_acc(VVW, VMUL, c+i*num_elements+j, i*num_elements+a, j*num_elements+b);
		}
	}


	int row = 7;
	for(int k = 0; k < num_elements; k++){
		vbx_acc(VVW, VMUL, c+k, a, k*num_elements+b);
	}
	//vbx(VVW, VADD, c, a, a);

	/*
		VV,SV,VE,SE,VS                     , SCALAR, VECTOR, ENUMERATE
		W,H,B? WWW, HHH, BBB, WHB
		S,U? SSS, UUU,SUS,USS,SSU	
	*/

	/*


		VADD, VADDC, VSUB, VSUBB, VMUL, VMULLO
		VSHL, VMULHI, VSHR, VADDFXP? VSUBFXP, VMULFXP
		VSLT, VSGT, VMOV, VCMV_?
		VAND, VXOR, VOR, VABSDIFF
		vbx_dma_to_vector()?

	*/

	//vbx_word_t * vdest, *srcA, *srcB;

	//vbx_set_vl(length, row, depth)
	//vbx_set_2D(rows, incDest2, incSrcA2, incSrcB2)
	//vbx_set_3D(depth, incDest3, inSrcA3, inSrcB3)
	
	
//////////////////////////////////////////////////////////////////////////////
	//wait for all vector instructions to finish
	vbx_sync();

	// 2. time
	//vbxsim_print_stats();
	//stats.reset_cycle_count();
	vbxsim_print_stats_extended();
	summarizeStats(&stats);

	//print out vector c
#ifdef PRINT_CHECK
	printMatrixInt(a, num_elements);
	//printMatrixInt(b, num_elements);
	printMatrixInt(b+row*num_elements*num_elements, num_elements);
	printMatrixInt(c, num_elements);
	//printVectorInt(c, num_elements);
	//printVectorInt(sum, 1);	
#endif

	mm_cpu(num_elements);
}





void mm_v1(int num_elements){
	// 1. time
	struct simulator_statistics stats = vbxsim_get_stats();
	//stats.reset_cycle_counts();	
	summarizeStats(&stats);



////////////////////////////////////////////////////////////////////
	//Allocate vectors in scratchpad
	vbx_word_t* a = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );
	vbx_word_t* b = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );
	vbx_word_t* c = vbx_sp_malloc( num_elements*num_elements*sizeof(vbx_word_t) );

	//vbx_word_t* sum = vbx_sp_malloc(1*sizeof(vbx_word_t));

	//Set vector length, then compute 4*[1,2,3,...,10]
	vbx_set_vl(num_elements);


        //1.init
	for(int j = 0; j < num_elements; j++){
		vbx(SEW, VADD, j*num_elements+a, j*j, 0);
		vbx(SEW, VADD, j*num_elements+b, j, 0);
	}

	//2. multiply (note, b is transposed)
	
	for(int i =0 ; i < num_elements; i++){
		for(int j =0 ; j < num_elements;j++){	
			vbx_acc(VVW, VMUL, c+i*num_elements+j, i*num_elements+a, j*num_elements+b);
		}
		printf("Done %d / %d\n", i, num_elements);
	}

	
	//vbx(SEW,VADD,a,1,0); //a = [1,2,3,...,10]
	//vbx(SVW,VMOV,b,4,0); //b = [4,4,....,4]
	//vbx(VVW,VMUL,c,a,b); //c = a * b
	
	//vbx_acc(VVW, VMUL, sum, a, b);



	/*
		VV,SV,VE,SE,VS                     , SCALAR, VECTOR, ENUMERATE
		W,H,B? WWW, HHH, BBB, WHB
		S,U? SSS, UUU,SUS,USS,SSU	
	*/

	/*


		VADD, VADDC, VSUB, VSUBB, VMUL, VMULLO
		VSHL, VMULHI, VSHR, VADDFXP? VSUBFXP, VMULFXP
		VSLT, VSGT, VMOV, VCMV_?
		VAND, VXOR, VOR, VABSDIFF
		vbx_dma_to_vector()?

	*/

	//vbx_set_vl(length, rows)
	//vbx_set_2D(rows, incDest2?, incSrcA2?, incSrcB2?)

	//vbx_word_t * vdest, *srcA, *srcB;

	//vbx_set_vl(length, row, depth)
	//vbx_set_2D(rows, incDest2, incSrcA2, incSrcB2)
	//vbx_set_3D(depth, incDest3, inSrcA3, inSrcB3)
	
	
//////////////////////////////////////////////////////////////////////////////
	//wait for all vector instructions to finish
	vbx_sync();


	// 2. time
	//vbxsim_print_stats();
	//stats.reset_cycle_count();
	vbxsim_print_stats_extended();
	summarizeStats(&stats);

	//print out vector c
#ifdef PRINT_CHECK
	printMatrixInt(a, num_elements);
	printMatrixInt(b, num_elements);
	printMatrixInt(c, num_elements);
	//printVectorInt(c, num_elements);
	//printVectorInt(sum, 1);	
#endif

	mm_cpu(num_elements);
/*
	printf( "%f", c[0] );
	int i;
	for( i=1; i<num_elements; i++ ) {
		printf( ",%f", c[i] );
	}
	printf( "\n" );


	printf("sum = %f\n", sum[0]);
*/

}


int main(int argc, char* argv[])
{

#if VBX_SIMULATOR==1
	//initialize with 4 lanes,and 64kb of sp memory
	//word,half,byte fraction bits 16,15,4 respectively

	// num_lanes = 4
        // scratchpad_capacity_kb = 64
	// max_masked_waves = 256??
	// fxp_word_frac_bits = 6?
	// fxp_half_frac_bits = 5?
	// fxp_byte_frac_bits = 4?
	vbxsim_init(10, 640000, 256, 16, 15, 4,0,0 );
vbxsim_acc_overflow_debug_level(IGNORE);

#endif

if(argv[1] == 0 || argv[2] == 0){
printf("PLEASE INPUT VERSION AND MATRIX SIZE, such as: test-c.elf 2 512\n"); 
return -1;
}

//#ifdef V1
int num_elements = atoi(argv[2]);
int version = atoi(argv[1]);
printf("RUNNING %d VERSION, with %d x %d matrix\n", version, num_elements, num_elements);
if(version == 1)
	mm_v1(num_elements);
//#endif
//#ifdef V2
if(version == 2)
	mm_v2_1(num_elements);
//#endif
//#ifdef V3
	//mm_v2_1();
	//mm_v3();
if(version == 3)
	mm_v3_1(num_elements);
//#endif
	return 0;
}
