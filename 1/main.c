#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct{
	int id;
	long count;
} bucket_t;

long getNumLines(char* filename){
	char c;
        long num_lines = 0;


        FILE *input = fopen(filename, "r");
        if (input == NULL) {
                printf("Error: Couldn't open file.\n");
                return 1;
        }

        while ((c = fgetc(input)) != EOF) {
                if (c == '\n') {
                        num_lines++;
                }
        }

        fclose(input);
	return num_lines;
}

int printBuckets(bucket_t* buckets, long num_lines){
	for(long i=0; i < num_lines; i++){
		printf("bucket[%ld]: id=%d, count=%ld\n", i, buckets[i].id, buckets[i].count);
	}
	return 0; 
}

int countEnteries(bucket_t* buckets, char* filename, long num_lines){
	char c;
	char line[256];

	FILE *input = fopen(filename, "r");
	if (input == NULL) {
                printf("Error: Couldn't open file.\n");
                return 1;
        }

	while(fgets(line, sizeof(line), input) != NULL) {
		int id = atoi(line);
		bool found = false;
		for(long i=0; i < num_lines; i++){
			if (buckets[i].id == id) {
				buckets[i].count++;
				found = true;
				break;
			}
		}
		if (found == false){
			for (long i = 0; i < num_lines; i++){
				if (buckets[i].id == -1){
					buckets[i].id = id;
					buckets[i].count++;
					break;
				}
			}
		}
		
	}

	fclose(input);
	
	return 0;
}

int compareBucketsHigh(const void *a, const void *b) {
	const bucket_t* bucketA = (const bucket_t*)a;
	const bucket_t* bucketB = (const bucket_t*)b;

	return (bucketB->count - bucketA->count);
}

int compareBucketsLow(const void *a, const void *b) {
        const bucket_t* bucketA = (const bucket_t*)a;
        const bucket_t* bucketB = (const bucket_t*)b;

        return (bucketA->count - bucketB->count);
}

int main(int argc, char *argv[]){
	if (argc !=2) {
		printf("Error: Please provide a single input file");
		return 1;
	}

	char* filename = argv[1];
	bucket_t* buckets = NULL;
	long num_lines = getNumLines(filename);
	
	printf("Total lines: %ld\n", num_lines);
	
	buckets = (bucket_t*)malloc(num_lines * sizeof(bucket_t));
	if (buckets == NULL) {
		printf("Error: Couldn't allocate ID's array.\n");
		return 1;
	}

	for(long i=0; i < num_lines; i++){
		buckets[i].id = -1;
		buckets[i].count = 0;
	}

	printBuckets(buckets, num_lines);
	printf("== FILLING BUCKETS ==\n");
	countEnteries(buckets, filename, num_lines);
	printBuckets(buckets, num_lines);
	
	printf("== SORTING BUCKETS HIGH ==\n");
	qsort(buckets, num_lines, sizeof(bucket_t), compareBucketsHigh);
	printBuckets(buckets, num_lines);
	
	printf("== 3 MOST COMMON ==\n");
	printBuckets(buckets, 3);
	
	printf("== 3 MOST COMMON PRODUCT ==\n");
	long product = buckets[0].id * buckets[1].id * buckets[2].id;
	printf("%ld\n", product);
	
	printf("== SORTING BUCKETS LOW ==\n");
	qsort(buckets, num_lines, sizeof(bucket_t), compareBucketsLow);
	printBuckets(buckets, num_lines);

	// Find starting idx of lowest bucket (first bucket with id == -1)
	long idx = 0;
	for(long i = 0; i < num_lines; i++){
		if (buckets[i].id != -1) {
			idx = i;
			break;
		}
	}

	printf("== 3 LEAST COMMON ==\n");
	bucket_t low3Buckets[3];
	low3Buckets[0] = buckets[idx];
	low3Buckets[1] = buckets[idx+1];
	low3Buckets[2] = buckets[idx+2];
	printBuckets(low3Buckets, 3);
	
	printf("== 3 LEAST COMMON PRODUCT ==\n");
	product = low3Buckets[0].id * low3Buckets[1].id * low3Buckets[2].id;
	printf("%ld\n", product); 			
	return 0;
}	
