#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<math.h>
#define N 490
#define M 14
#define N2 210

typedef struct {
    double v_steady;
    double t_fall;
    double t_steady;
    int order;
} datapointer;
//defining struct
struct datapoint{
	double v_steady;
	double t_fall;
	double t_steady;
	int class_id;
};
struct rank{
	int class_id;
	long double distance_id;
	
	
};
struct reference{
	double v_steady;
	double t_fall;
	double t_steady;
	int class_id;
	
};
//minimum function
double min(double a,double b){
	double minimum;
	if(a>b)
	minimum=b;
	else
	minimum=a;
	return minimum;
}
//maximum function
double max(double a,double b){
	double maximum;
	if(a>b)
	maximum=a;
	else
	maximum=b;
	return maximum;
}
//distance functions
long double manhattan_distance(struct datapoint test,struct reference ref)
{
	long double distance= fabs((test.v_steady)-(ref.v_steady))+fabs((test.t_fall)-(ref.t_fall))+fabs((test.t_steady)-(ref.t_steady));
	return distance;
}
long double euclid_distance(struct datapoint test,struct reference ref)
{
	long double distance= sqrt(pow((test.v_steady)-(ref.v_steady),2)+pow((test.t_fall)-(ref.t_fall),2)+pow((test.t_steady)-(ref.t_steady),2));
	return distance;
}
long double hassannat_distance(struct datapoint test,struct reference ref)
{
	long double sum=0.0;
	long double dist1;
	long double dist2;
	long double distx;
	long double disty;
	long double distance;
	if(min(test.v_steady,ref.v_steady)>=0)
	{
		dist1=(1+min(test.v_steady,ref.v_steady))/(1+max(test.v_steady,ref.v_steady));
		dist2=1-dist1;
		sum=sum+dist2;
	}
	else
	{
		distx=(1+min(test.v_steady,ref.v_steady)+abs(min(test.v_steady,ref.v_steady)));
		disty=(1+max(test.v_steady,ref.v_steady)+abs(min(test.v_steady,ref.v_steady)));
		dist1=distx/disty;
		dist2=1-dist1;
		sum=sum+dist2;
	}
	if(min(test.t_fall,ref.t_fall)>=0)
	{
		dist1=(1+min(test.t_fall,ref.t_fall))/(1+max(test.t_fall,ref.t_fall));
		dist2=1-dist1;
		sum=sum+dist2;
	}
	else
	{
		distx=(1+min(test.t_fall,ref.t_fall)+abs(min(test.t_fall,ref.t_fall)));
		disty=(1+max(test.t_fall,ref.t_fall)+abs(min(test.t_fall,ref.t_fall)));
		dist1=distx/disty;
		dist2=1-dist1;
		sum=sum+dist2;
	}
	if(min(test.t_steady,ref.t_steady)>=0)
	{
		dist1=(1+min(test.t_steady,ref.t_steady))/(1+max(test.t_steady,ref.t_steady));
		dist2=1-dist1;
		sum=sum+dist2;
	}
	else
	{
		distx=(1+min(test.t_steady,ref.t_steady)+abs(min(test.t_steady,ref.t_steady)));
		disty=(1+max(test.t_steady,ref.t_steady)+abs(min(test.t_steady,ref.t_steady)));
		dist1=distx/disty;
		dist2=1-dist1;
		sum=sum+dist2;
	}
	distance=sum;
	return distance;
}

void swap(struct rank* a, struct rank* b);

// Partition function
int partition(struct rank arr[], int low, int high) {
    
    // Choose the pivot
    long double pivot = arr[high].distance_id;
    
    // Index of smaller element and indicates 
    // the right position of pivot found so far
    int i = low - 1;

    // Traverse arr[low..high] and move all smaller
    // elements to the left side. Elements from low to 
    // i are smaller after every iteration
    for (int j = low; j <= high - 1; j++) {
        if ((arr[j].distance_id) < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    
    // Move pivot after smaller elements and
    // return its position
    swap(&arr[i + 1], &arr[high]);  
    return i + 1;
}

// The QuickSort function implementation
void quickSort(struct rank arr[], int low, int high) {
    if (low < high) {
        
        // pi is the partition return index of pivot
        int pi = partition(arr, low, high);

        // Recursion calls for smaller elements
        // and greater or equals elements
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}
//swap function
void swap(struct rank* a, struct rank* b) {
    struct rank t = *a;
    *a = *b;
    *b = t;
}
// quickSort(arr, 0, n - 1);
int largest(long double array[], int n) {
    int i;
    long double max = array[0];
    int max_index;

    // Traverse array elements from second and
    // compare every element with current max
    for (i = 1; i <= n; i++){
	
        if (array[i] >= max){
		
            max = array[i];
            max_index=i;
        }
}
    return max_index;
}

//ensemble knn function
int ensembleknn(struct datapoint test[],struct reference ref)
{
	int i;
	int j;
	int result;
	long double weighted_sum[M+1];
	for(int y=1;y<M+1;y++)
	{
		weighted_sum[y]=0.0;
	}
	
	struct rank arr[N];
	for(int index=0;index<N;index++){
		arr[index].distance_id=hassannat_distance(test[index],ref);
		arr[index].class_id=test[index].class_id;
	}
	quickSort(arr, 0, N-1);
	for(int classid=1;classid<=M;classid++){
	
	for(i=1;i<=sqrt(N);i++){
		if((i%2)!=0){
		
		for(j=0;j<=i;j++){
		if (arr[j].class_id==classid	)
		{
			weighted_sum[classid]=weighted_sum[classid]+(1/log2(2+j));
		}
		}
}
	}
	
}
result=largest(weighted_sum,M);
return result;
}
//accuracy function 
/*
int accuracy(struct datapoint test[],struct reference ref)
{
	int idk=ref.class_id;
	int id=ensembleknn(test,ref);
	if(id==idk)
	return 1;
	else
	return 0;
	

}
*/
int iinc(struct datapoint test[],struct reference ref)
{
	long double sum;
	long double loc_sum[M+1];
	long double result;
	for(int j=0;j<N+1;j++)
	{
		loc_sum[j]=0.0;
	}
	
	
	
	struct rank arr[N];
	for(int index=0;index<N;index++){
		arr[index].distance_id=hassannat_distance(test[index],ref);
		arr[index].class_id=test[index].class_id;
	}
	quickSort(arr, 0, N-1);
	for(int loc_class=1;loc_class<=M;loc_class++)
	{
	
	for(int i=0;i<N;i++)
	{
		if(arr[i].class_id==loc_class)
		{
			loc_sum[loc_class] = loc_sum[loc_class] + (1/(i+1));
		}
		
	}
}
	result=largest(loc_sum,M);
return result;
	
}
//main function
int main(){ 
struct datapoint x[N];
struct reference test[N2];
struct reference ref;
    FILE *file = fopen("trennew.csv", "r");
    
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    //dynamically allocated array of struct datapoint to load CSV training data from file
    datapointer *datachk = NULL;
    int count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
       datachk = (datapointer*)realloc(datachk, sizeof(datapointer) * (count + 1));
        if (datachk == NULL) {
            perror("Error reallocating memory");
            fclose(file);
            return 1;
        }
        
        // Parse the line into the struct
        sscanf(line, "%d,%lf,%lf,%lf", &datachk[count].order, &datachk[count].v_steady, &datachk[count].t_fall, &datachk[count].t_steady);
        count++;
    }
    fclose(file);
    //pushing training data into new array of struct
    for (int index=0;index<N;index++)
    {
    	x[index].v_steady=datachk[index].v_steady;
    	x[index].t_fall=datachk[index].t_fall;
    	x[index].t_steady=datachk[index].t_steady;
    	x[index].class_id=datachk[index].order;
	}
    // Print the loaded training data
    for (int i = 0; i < N; i++) {
        printf("Data Point %d: v_steady=%f, t_fall=%f, t_steady=%f, index=%d\n", 
               i, x[i].v_steady, x[i].t_fall, x[i].t_steady, x[i].class_id);
    }
    FILE *file2 = fopen("test.csv", "r");
     if (file2 == NULL) {
        perror("Error opening file");
        return 1;
    }
    //dynamically allocated array of struct datapoint to load CSV testing data from file
    
    datapointer *datachk2 = NULL;
    int count2 = 0;
    char line2[256];
    while (fgets(line2, sizeof(line2), file2)) {
       datachk2 = (datapointer*)realloc(datachk2, sizeof(datapointer) * (count2 + 1));
        if (datachk2 == NULL) {
            perror("Error reallocating memory");
            fclose(file2);
            return 1;
        }
        
        // Parse the line into the struct
        sscanf(line2, "%d,%lf,%lf,%lf", &datachk2[count2].order, &datachk2[count2].v_steady, &datachk2[count2].t_fall, &datachk2[count2].t_steady);
        count2++;
    }
    fclose(file2);
    
    //pushing testing data into new array of struct
    for (int index=0;index<count2;index++)
    {
    	test[index].v_steady=datachk2[index].v_steady;
    	test[index].t_fall=datachk2[index].t_fall;
    	test[index].t_steady=datachk2[index].t_steady;
    	test[index].class_id=datachk2[index].order;
	}
	
	// Print the loaded testing data
    for (int i = 0; i < count2-1; i++) {
        printf("Data Point %d: v_steady=%f, t_fall=%f, t_steady=%f, index=%d\n", 
               i, test[i].v_steady, test[i].t_fall, test[i].t_steady, test[i].class_id);
    }
    /*
	float q=accuracy(x,test);
	printf("accuracy is %f",q);
    */
    //accuracy checking
    
    struct reference test_ref;
    int krount=0;
    int id;
    //int accux;
    /*
    for(int index=0;index<count2;index++)
    {
    	test_ref.v_steady=test[index].v_steady;
    	test_ref.t_fall=test[index].t_fall;
    	test_ref.t_steady=test[index].t_steady;
    	test_ref.class_id=test[index].class_id;
    	id=ensembleknn(x,test_ref);
	if(id==test_ref.class_id)
	krount=krount+1;
    //	accux=accuracy(x,test_ref);
    //	krount=krount+accux;
	}
	float accu=(krount/195)*100;
	printf("accuracy is %f\n",accu);
	*/
    //ref point input
    ref.t_fall= 0.0801148	;
	ref.t_steady=  0.0254277;
	ref.v_steady= -1.51865	;
    int feature_number = 13;
    printf("v_steady = %lf, t_fall = %lf , t_settle = %lf, test class = %d \n",ref.v_steady,ref.t_fall,ref.t_steady,feature_number);
	int z=ensembleknn(x,ref);
	printf("EKNN class is %d\n",z);
	int ik=iinc(x,ref);
	printf("IINC class is %d\n",ik);
	/*
	printf("Data Point : v_steady=%f, t_fall=%f, t_steady=%f, index=%d\n", 
            test_ref.v_steady, test_ref.t_fall, test_ref.t_steady, test_ref.class_id);
            */
    // Free the allocated memory
    free(datachk);
    free(datachk2);
    return 0;
}
