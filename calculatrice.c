#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>


void delete_float(float *table, int *size, int index){
    for(int i=index; i<*size-1; i++){
        *(table+i)=*(table+i+1);
    }
    (*size)--;
}

void delete_char(char *table, int *size, int index){
    for(int i=index; i<*size-1; i++){
        *(table+i)=*(table+i+1);
    }
    (*size)--;
}


int main() {
    char equation[200];      //bach tktb l'equation 
    char equal;     // ghi zayda 
    int k=0;    // indicator l chaine dyal equation
    float result=0.0;   // finale result 
    char input[50];      // bach nkhdmha f 'atof' bach ndoz mn char l float
    int j=0;    // indictor l chaine dyla input
    int num_count=0; // indicator l chaine dyal numbers
    float numbers[50];  // chaine bach n enregistrer l2ar9am li 3ndi f l'equaiton
    char operations[50];    // bach njm3 fiha les operation li kaynin f l'equation mrtbin;
    int op_count=0;     // indicator l chaine dyal operations


    printf("============================\n");
    printf("\tCALCULATRICE\t\n");
    printf("============================\n");

    while(true){
        printf("calc> ");
        scanf(" %[^\n]",equation); 
        getchar(); 

        k=strlen(equation);   // bahc n3rf size dyal chaine bla '\0'
        if (k == 0) continue;
        
        // printf("equation = %s\n", equation);    // ghi zaydha bach n3rf wach chaine tktbat mzyan
        
        if(strcmp(equation,"exit")==0) break;   // wa hadi bayna lach 

        j = 0;
        input[0] = '\0';
        num_count = 0;
        op_count = 0;
        
        for(int i=0;i<k;i++){   
            if((equation[i]>='0' && equation[i]<='9') || equation[i] == '.'){
                input[j++]=equation[i]; // bach n7t numbers f chaine bach n9d nrdha float
                input[j]='\0';
            }else if(equation[i]=='+' || equation[i]=='-' || equation[i]=='*' || equation[i]=='/'){
                if(j>0){
                    numbers[num_count++] = (float)atof(input);  // bach n enregistrer numbers msstfin
                    j = 0;
                    input[0] = '\0';    // bach n reinstaller chaine input l next number
                }else{
                    printf("Error: operator '%c'.\n", equation[i]); // l'utulisateur y9d ydkh chi charachter ydir problem 
                    num_count = 0; 
                    op_count = 0;
                    break;
                }
                operations[op_count++]=equation[i];
            }else if(equation[i]==' ' || equation[i]=='\t'){ // bach nskipi les espaces
                continue;
            }else{
                printf("Error: character '%c'.\n", equation[i]); // l'utulisateur madkh la ra9m la operation
                num_count = 0; 
                op_count = 0;
                break;
            }
        }
        if(j>0){
            numbers[num_count++]=(float)atof(input);
            input[0]='\0';
            j=0;
        }

        // if (num_count > 0) {
        //     printf("numbers: ");
        //     for (int a = 0; a < num_count; a++) printf("%.2f ", numbers[a]); // ghi bach n verifier les nombres li 3ndi 
        //     printf("\noperations: ");
        //     for (int b = 0; b < op_count; b++) printf("%c ", operations[b]); // tahy aghi bach n3rf les operation li 3ndi
        //     printf("\n\n");
        // }

        for(int i=0;i<op_count; ){
            if(operations[i]=='*'){
                numbers[i]=numbers[i]*numbers[i+1];
                delete_float(numbers,&num_count,i+1);
                delete_char(operations,&op_count,i);
            }else if(operations[i]=='/'){
                if(numbers[i+1]==0){
                    printf("impossible !!!!!!!!");
                    op_count=0;
                    num_count=0;
                    break;
                }
                numbers[i]=numbers[i]/numbers[i+1];
                delete_float(numbers,&num_count,i+1);
                delete_char(operations,&op_count,i);
            }else{
                i++;
            }
        }    
        
        
        for(int i=0;i<op_count; ){  
            if(operations[i]=='+'){
                numbers[i]=numbers[i]+numbers[i+1];
                delete_float(numbers,&num_count,i+1);
                delete_char(operations,&op_count,i);
            }else if(operations[i]=='-'){
                numbers[i]=numbers[i]-numbers[i+1];
                delete_float(numbers,&num_count,i+1);
                delete_char(operations,&op_count,i);
            }else{
                i++;
            }
        }

        printf("-->> = %.2f\n",numbers[0]);

    }
    
    return 0;
}