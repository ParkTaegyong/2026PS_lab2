#include "main_function.h"

char kname[2][10] = {"A+~F", "P/F"};
int loadData(struct st_class* c[]){
	int count=0;
	FILE* file;

	file=fopen("classes.txt", "r");
	while(!feof(file)){
		c[count] = (struct st_class*)malloc(sizeof(struct st_class));
		int r = fscanf(file, "%d %s %d %d", &(c[count]->code),c[count]->name, &(c[count]->unit), &(c[count]->grading));
		if(r < 4) break;
		count++;
	}
	fclose(file);
	return count;
}

void printAllClasses(struct st_class* c[], int csize){
	for(int i=0; i<csize; i++){
		printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
	}
}

void saveAllClasses(struct st_class* c[], int csize){
	FILE* file;
	file = fopen("classes.txt", "w");
	for(int i=0; i<csize; i++){
		fprintf(file, "%d %s %d %d\n",c[i]->code, c[i]->name, c[i]->unit, c[i]->grading);
	}
	fclose(file);	
}

void findClasses(char* name, struct st_class* c[], int csize){
	int count = 0;

	printf("Searching (keyword : %s)\n", name);
	for(int i=0; i<csize; i++){
		if(strstr(c[i]->name, name)){
			printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
			count++;
		}
	}
	printf("%d classes found.\n", count);
}

int applyMyClasses(int my[], int msize, struct st_class* c[], int csize){
    int class_code;
    
   
    while(1){
        int find_class = 0;
        int find = 0;
        if(msize >= 10){
            printf("You can enroll in up to 10 courses.");
            break;
        }
        printf("Enter a class code > ");
        scanf("%d",&class_code);
        // 입력받은 과목배열이랑 my[]에 포함되어있는지 확인
        // 중복이라면 경고 문고 출력 및 msize 리턴 후 해당 함수 종료
        int duplicate = 0;
        for(int i=0; i<msize; i++){
            if(my[i] == class_code){
                printf("This class has already been registered.\n");
                printf("Please try again");
                duplicate = 1;
            }
        }
        if(duplicate) continue; // 중복된경우 다시 입력 유도

        // 중복되지 않은 class code일 경우
        // 수업 목록에 해당 class code가 있는지 확인
        // 있으면 추가
        for(int i=0; i<csize; i++){
            if(c[i]->code == class_code){
                find =1;
                find_class = i;
                break;
            }
        }
        // 존재하지 않는 class code인 경우 경고문 출력
        if(find == 0){
            printf("No class code\n");
        }
        else if(find == 1){
            my[msize] = class_code;
            msize += 1;
            printf("[%d] %s [credit %d - %s]\n",c[find_class]->code, c[find_class]->name, c[find_class]->unit, kname[c[find_class]->grading-1]);
        }
        int run;
        printf("Add more?(1:Yes 2:No) > ");
        scanf("%d",&run);
        if(run != 1) break;
    }
    
	return msize;
}

int addNewClass(struct st_class* c[], int csize){
// Caution : Don't allow the duplicate class code.
// You must complete this function.

	struct st_class* p = (struct st_class*)malloc(sizeof(struct st_class));

	printf(">> code number > ");
	scanf("%d", &(p->code));
	printf(">> class name > ");
	scanf("%s", p->name);
	printf(">> credits > ");
	scanf("%d", &(p->unit));
	printf(">> grading (1: A+~F, 2: P/F) > ");
	scanf("%d", &(p->grading));
    //이미 추가된 등록코드인지 확인
    for(int i=0; i< csize; i++){ 
        if(c[i]->code == p->code){
            printf("Caution : Duplicate code entry\n");
            return csize;
        }     
    }
    c[csize] = p;
    return csize + 1;
}

void editClass(struct st_class* c[], int csize){
	struct st_class* p;
	int code;
    int find =0;
	printf(">> Enter a code of class > ");
	scanf("%d", &code);
    
	
	// You must complete this section.
    // 입력된 코드에 해당되는 정보 찾기
      for(int i=0; i< csize; i++){ 
        if(c[i]->code == code){
            p = c[i];
            find = 1;
        }
    }
    if(find ==1){
	printf("> Current: [%d] %s [credits %d - %s]\n",p->code, p->name, p->unit, kname[p->grading-1]);
	printf("> Enter new class name > ");
	scanf("%s", p->name);
	printf("> Enter new credits > ");
	scanf("%d", &(p->unit));
	printf("> Enter new grading(1:Grade, 2: P/F) > ");
	scanf("%d", &(p->grading));

	printf("> Modified.\n");
    }
    else{
        printf("The entered code of class could not be found\n");
    }

}


void printMyClasses(int my[], int msize, struct st_class* c[], int csize){
    int find_class;
    for(int i=0; i<msize; i++){
         for(int j=0; j<csize; j++){
            if(c[j]->code == my[i]){
                printf("%d. [%d] %s [credit %d - %s]\n",i+1,c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);    
            }
        }   
    }
}

void saveMyClass(int my[], int msize, struct st_class* c[], int csize){
    FILE* file;
    file = fopen("my_classes.txt","w");

    int total_credits = 0;
    int grade_credits = 0;
    int pf_credits = 0;
    fprintf(file,"My classes\n");
    for(int i=0; i < msize; i++){
        for(int j=0; j < csize; j++){
            if(c[j]->code == my[i]){
                fprintf(file,"%d. [%d] %s [credit %d - %s]\n",i+1,c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]); 
                total_credits += c[j]->unit;
                if(c[j]->grading == 1)
                    grade_credits += c[j]->unit;
                else
                    pf_credits += c[j]->unit;
                break;
            }
        }
    }
    fprintf(file,"All : %d classes, %d credits (A+~F %d credits, P/F %d credits)",msize,total_credits,grade_credits,pf_credits);
	
    fclose(file);
} 