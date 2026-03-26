#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int checkNumberOnes( char *valueBinChar);
void convertInputToValueArray(char inputUser[], int maxValue, int numValue);
char* intToBinary(int numValue, int value);
void rutGonBieuThuc(char*** table, int maxIndex,int numLength);
void fillTable( char** stringValue, int numLength);
int deleteSameValue( char** stringValue, int numLength);
int compareArr( char* arr1, char* arr2);
void updateMemory( int indexNewStr);
void deleteDuplicates(char** arr, int length);
char* runCode(char *numvalueEdit, char *strEdit);
int checkSuiValue(char *arr1, char *arr2, int numValue);
void fillCmpTable(char **finalStr,int indexSpeStr, int lengInt);
void convertToAlpha(char *arr);
char *progress(char *numvalueEdit, char *strEdit);
void resetGlobalVariables();
void freeAllMemory();


int count = 0;
char **str = NULL;
char **specialStr = NULL;
int indexSpecialStr = 0;
int numLength = 0;
int currentFill = 0;
int lastFill = 0;
int numValue = 0;
int locationSame = -1;
int maxIndex = 0;
int anythingChange = 0;
char **strIntial = NULL;
int cmpTable[100][100]= {0};
int lengIntial = 0;
char **outputStr = NULL;
int outputLength = 0;
char alphaChar[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char outputStingFinal[1000] = "";
char progressOutput[100000];



// int main(){

//     printf( "%s\n",runCode("4", " 2 3  6 7 12 13 14 15 "));
//     resetGlobalVariables();
//     printf( "%s\n",runCode("4", "0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 "));
//     resetGlobalVariables();


//     return 0;
// }

void resetGlobalVariables() {
    // Free memory trước khi reset
    freeAllMemory();
    
    // Reset các biến số
    count = 0;
    indexSpecialStr = 0;
    numLength = 0;
    currentFill = 0;
    lastFill = 0;
    numValue = 0;
    locationSame = -1;
    maxIndex = 0;
    anythingChange = 0;
    lengIntial = 0;
    outputLength = 0;
    
    // Reset các pointer
    str = NULL;
    specialStr = NULL;
    strIntial = NULL;
    outputStr = NULL;
    
    // Reset arrays
    memset(cmpTable, 0, sizeof(cmpTable));
    memset(outputStingFinal, 0, sizeof(outputStingFinal));
    memset(progressOutput, 0, sizeof(progressOutput));
}


void freeAllMemory() {

    if (str != NULL) {
        str = NULL;
    }
    
    if (specialStr != NULL) {
        specialStr = NULL;
    }

    if (strIntial != NULL) {
        strIntial = NULL;
    }

    if (outputStr != NULL) {
        outputStr = NULL;
    }
}

char* runCode(char *numvalueEdit, char *strEdit){
    
    resetGlobalVariables();

    numValue = atoi(numvalueEdit);

    int maxValueOfStr = pow(2, numValue) - 1;
    //ruGonBieuThuc(5, str);
    convertInputToValueArray(strEdit, maxValueOfStr, numValue);

    while(anythingChange != 0){
        anythingChange = 0;
        fillTable(str, currentFill+1);
        lastFill = currentFill;
    }

    deleteDuplicates(specialStr, indexSpecialStr);

    char **finalStr = NULL;

    int lenghtSpecialStr = 0;
    //sprintf( progressOutput + strlen(progressOutput) ,"final String:\n");
    for(int i=0; i< indexSpecialStr; i++){
        if(strcmp(specialStr[i], "0") != 0){
            //sprintf( progressOutput + strlen(progressOutput) ,"String: %s\n", specialStr[i]);
            lenghtSpecialStr++;
            finalStr = (char **)realloc(finalStr, lenghtSpecialStr * sizeof(char *));
            finalStr[lenghtSpecialStr -1] = (char*)malloc(100 * sizeof(char));
            strcpy(finalStr[lenghtSpecialStr -1], specialStr[i]);
        }
        
    }

    fillCmpTable( finalStr,lenghtSpecialStr, lengIntial);

    if(strcmp(outputStingFinal, "") == 0){
        strcpy(outputStingFinal, "1");
    }

    free(str);
    free(specialStr);
    return outputStingFinal;
}

char *progress(char *numvalueEdit, char *strEdit){
    resetGlobalVariables();
    progressOutput[0] = '\0';
    runCode(numvalueEdit, strEdit);
    return progressOutput;
}


void fillCmpTable(char **finalStr,int indexSpeStr, int lengInt){
    int countNumberOnes = 0;
    sprintf( progressOutput + strlen(progressOutput) ,"Short output:\n");
    for(int i=0; i< indexSpeStr;i++){
        sprintf( progressOutput + strlen(progressOutput) ,"%s \n", finalStr[i]);
    }
    //sprintf( progressOutput + strlen(progressOutput) ,"Number of elements = %d, Base input length = %d\n", indexSpeStr, lengInt);
    for(int i=0; i< indexSpeStr; i++){
        for(int j = 0; j< lengInt; j++){
            //sprintf( progressOutput + strlen(progressOutput) ,"Checking finalStr[%d]=%s and strIntial[%d]=%s\n", i, finalStr[i], j, strIntial[j]);
            if(checkSuiValue(finalStr[i], strIntial[j], numValue) == 1){
                cmpTable[i][j] = 1;
            }
        }
    }

    sprintf( progressOutput + strlen(progressOutput) ,"first table: \n");
        for(int i=0; i< indexSpeStr; i++){
        for(int j = 0; j< lengInt; j++){
            //sprintf( progressOutput + strlen(progressOutput) ,"%d ", cmpTable[i][j]);
            sprintf( progressOutput + strlen(progressOutput) ,"%d ", cmpTable[i][j]);
        }
        //sprintf( progressOutput + strlen(progressOutput) ,"\n");
        sprintf( progressOutput + strlen(progressOutput) ,"\n");
    }

    sprintf( progressOutput + strlen(progressOutput) ,"short table: \n");
    for(int j = 0; j< lengInt; j++){
        countNumberOnes = 0;
        for(int i = 0; i<indexSpeStr; i++){
            if(cmpTable[i][j] == 1)
            {
                countNumberOnes++;
            }
            if(countNumberOnes >1){
                for(int k = 0; k< indexSpeStr; k++){
                    cmpTable[k][j] = 0;
                }
                break;
            }
        }
    }

    for(int i=0; i< indexSpeStr; i++){
        for(int j = 0; j< lengInt; j++){
            //sprintf( progressOutput + strlen(progressOutput) ,"%d ", cmpTable[i][j]);
            sprintf( progressOutput + strlen(progressOutput) ,"%d ", cmpTable[i][j]);
        }
        //sprintf( progressOutput + strlen(progressOutput) ,"\n");
        sprintf( progressOutput + strlen(progressOutput) ,"\n");
    }

    sprintf( progressOutput + strlen(progressOutput) ,"----------------------\n");
    for(int i=0; i< indexSpeStr; i++){
        for(int j = 0; j< lengInt; j++){
            if(cmpTable[i][j] == 1){
                outputStr = (char **)realloc(outputStr, (outputLength + 1) * sizeof(char *));
                outputStr[outputLength] = (char*)malloc(100 * sizeof(char));
                strcpy( outputStr[outputLength], finalStr[i]);
                outputLength++;
                
            }
            
        }
    }
    
    outputLength = deleteSameValue(outputStr, outputLength);

    for(int i = 0; i< outputLength; i++){
        sprintf( progressOutput + strlen(progressOutput) ,"Output value: %s\n", outputStr[i]);
    }

    sprintf( progressOutput + strlen(progressOutput) ,"Final Output -->>> view at result\n");
    for(int i=0; i< outputLength; i++){
        convertToAlpha(outputStr[i]);
        if( i< outputLength -1)
            strcat(outputStingFinal, " + ");
    }
    //sprintf( progressOutput + strlen(progressOutput) ,"%s\n", outputStingFinal);
}

void convertToAlpha(char *arr){
    char signChar = '\'';
    char temp[100] = "";
    int indexTemp = 0;
    for(int i = 0; i< numValue; i++){
        if( arr[i] != '-' ){
            temp[indexTemp] = alphaChar[i];
            indexTemp++;
            if(arr[i] == '0'){
            temp[indexTemp] = signChar;
            indexTemp++;
            }
        }
    }
    //sprintf( progressOutput + strlen(progressOutput) ,"%s", temp);
    strcat(outputStingFinal, temp);

}


int checkSuiValue(char *arr1, char *arr2, int numValue){
    for(int i = 0; i< numValue; i++){
        if(arr1[i] != '-' && arr1[i] != arr2[i]){
            return 0;
        }
    }
    return 1;
}

int deleteSameValue( char** stringValue, int numLength){
    for(int i=0; i< numLength -1; i++){
        for(int j=i+1; j< numLength; j++){
            if(strcmp(stringValue[i], stringValue[j]) == 0){
                for(int k=j; k< numLength - 1; k++){
                    strcpy(stringValue[k], stringValue[k + 1]);
                }
                numLength--; 
                j--; 
            }
        }   
    }

    return numLength;
}


void fillTable( char** stringValue, int numLength){  

    numLength = deleteSameValue(stringValue, numLength);

    sprintf( progressOutput + strlen(progressOutput) ,"---Fill Table--- (Number: %d) \n", numLength);
    for (int  i = 0; i < numLength; i++){
        specialStr = (char **)realloc(specialStr, (indexSpecialStr + 1) * sizeof(char *));
        specialStr[indexSpecialStr] = (char*)malloc(100 * sizeof(char));
        strcpy(specialStr[indexSpecialStr], stringValue[i]);
        indexSpecialStr++;
        //sprintf( progressOutput + strlen(progressOutput) ,"Special String Added: %s\n", specialStr[indexSpecialStr -1]);
        sprintf( progressOutput + strlen(progressOutput) ,"stringValue[%d] = %s\n", i, stringValue[i]);
    }
    sprintf( progressOutput + strlen(progressOutput) ,"----------------------\n");

 

    int *indexFast = (int*)calloc((numValue+1) , sizeof(int));

    char ***tableNumOnesp = (char***)malloc((numLength+1) * sizeof(char**));
    
    for(int i = 0; i <= numLength; i++) {
        tableNumOnesp[i] = (char**)malloc((numValue+1) * sizeof(char*));
        for(int j = 0; j <= numValue; j++) {
            tableNumOnesp[i][j] = (char*)malloc(100 * sizeof(char));
            strcpy(tableNumOnesp[i][j], "0");  // Khởi tạo "0"
        }
    }

    for(int i=0; i< numLength; i++){
        int tempIndext = checkNumberOnes(stringValue[i]);
        strcpy(tableNumOnesp[indexFast[tempIndext]][tempIndext] , stringValue[i]);
        //tableNumOnesp[indexFast[tempIndext]][tempIndext] = stringValue[i];
        indexFast[tempIndext]++;
    }

    // sprintf( progressOutput + strlen(progressOutput) ,"----- Index Fast -----\n");
    maxIndex = 0;
    for(int i = 0; i <= numValue; i++) {
        if( indexFast[i] >= maxIndex) {
            maxIndex = indexFast[i];
        }
        //sprintf( progressOutput + strlen(progressOutput) ,"indexFast[%d] = %d\n", i, indexFast[i]);
    }

    rutGonBieuThuc(tableNumOnesp, maxIndex, numLength);
    free(indexFast);
}

char* intToBinary(int numValue, int value) {
    char* binValueArr = (char*)malloc((numValue + 1) * sizeof(char));
    binValueArr[numValue] = '\0';  
    for(int i = numValue - 1; i >= 0; i--) {
        binValueArr[i] = ( value & 1) ? '1' : '0';  
        value >>= 1;
    }
    return binValueArr;
}

void convertInputToValueArray(char inputUser[], int maxValue, int numValue){
    int indexStr = 0;
    int temp = 0;
    for(int i=0; i < strlen(inputUser); i++){
        if((int) inputUser[i] >= 48 && (int) inputUser[i] <= 57){
            temp = (int) inputUser[i] - 48;
            loop:
            if(inputUser[i+1] != ' ' && inputUser[i+1] != '\0'){
                temp = temp * 10 + (int)inputUser[i+1] - 48;
                i++;
                goto loop;
            }
            // check max value of str
            if(temp > maxValue){
                sprintf( progressOutput + strlen(progressOutput) ,"Gia tri %d vuot qua gioi han %d\n", temp,maxValue);
                sprintf( progressOutput + strlen(progressOutput) ,"error over max value\n");
                break;
            }

            char* binData = intToBinary(numValue, temp);

            count++;
            str = (char **)realloc(str, count * sizeof(char *));
            str[indexStr] = (char*)malloc(100 * sizeof(char));
            strcpy(str[indexStr], binData);
            indexStr++;

            strIntial = (char **)realloc(strIntial, (lengIntial +1)*sizeof(char *));
            strIntial[lengIntial] = (char*)malloc(100 * sizeof(char ));
            strcpy(strIntial[lengIntial], binData);
            lengIntial++;

            free(binData);
        }
    }
    numLength = indexStr; 
    lastFill = indexStr;
    sprintf( progressOutput + strlen(progressOutput) ,"---Input--- (Number: %d)\n", numLength);
    for(int i=0; i<indexStr;i++){
        sprintf( progressOutput + strlen(progressOutput) ,"value[%d] = %s\n", i,str[i]);
    }
    sprintf( progressOutput + strlen(progressOutput) ,"\n");

    fillTable(str, numLength);


}

int checkNumberOnes( char valueBinChar[]){
    int numberOfOnes = 0;
    for(int i=0; i<strlen(valueBinChar); i++){
        if(valueBinChar[i] == '1'){
            numberOfOnes++;
        }
    }
    return numberOfOnes;
}

void rutGonBieuThuc( char*** table, int maxIndex, int numLength){

    int indexNewStr = 0;
    int ValueSui = 0;

    for(int col=0; col< numValue; col++){
        for(int row=0; row < maxIndex; row++){
            for(int nextRow = 0; nextRow < maxIndex; nextRow++){
                if(strcmp(table[row][col],"0") != 0 && strcmp(table[nextRow][col +1],"0") != 0)
                {
                    if(compareArr(table[row][col],table[nextRow][col +1]) == 1){
                        if(anythingChange == 0){

                            free(str);
                            str = NULL;
                            anythingChange = 1;
                        }
                        
                        str = (char **)realloc(str, (indexNewStr + 2) * sizeof(char *));
                        str[indexNewStr] = (char*)malloc(100 * sizeof(char));
                        
                        strcpy(str[indexNewStr], table[row][col]);
                        str[indexNewStr][locationSame] = '-';
                        indexNewStr++;

                        specialStr = (char **)realloc(specialStr, (indexSpecialStr + 1) * sizeof(char *));
                        specialStr[indexSpecialStr] = (char*)malloc(100 * sizeof(char));
                        strcpy(specialStr[indexSpecialStr],table[row][col] );
                        indexSpecialStr++;

                        str[indexNewStr] = (char*)malloc(100 * sizeof(char));
                        
                        strcpy(str[indexNewStr], table[nextRow][col+1]);
                        str[indexNewStr][locationSame] = '-';
                        indexNewStr++;

                        specialStr = (char **)realloc(specialStr, (indexSpecialStr + 1) * sizeof(char *));
                        specialStr[indexSpecialStr] = (char*)malloc(100 * sizeof(char));
                        strcpy(specialStr[indexSpecialStr],table[nextRow][col+1] );
                        indexSpecialStr++;

                        ValueSui = 1;
                        sprintf( progressOutput + strlen(progressOutput) ,"Comparing table[%d][%d] = %s and table[%d][%d] = %s\n",row, col, table[row][col], nextRow, col +1 ,table[nextRow][col +1]);
                    }
                    else {
                        
                    }
                }
      
                //skip_this:
            }
             if(ValueSui == 0 && strcmp(table[row][col],"0") != 0){

                sprintf( progressOutput + strlen(progressOutput) ,"Alone value table[%d][%d] = %s\n", row, col, table[row][col]);
            }
            ValueSui = 0;
        }

    }
    
   
    if(anythingChange == 0){
        sprintf( progressOutput + strlen(progressOutput) ,"No more change\n");
        free(table);
        return;
    }
    currentFill = deleteSameValue(str, indexNewStr);
    sprintf( progressOutput + strlen(progressOutput) ,"current fill value = %d\n", currentFill);
    //int k = deleteSameValue(str, indexNewStr-1);
    for(int i=0; i< currentFill; i++){
        sprintf( progressOutput + strlen(progressOutput) ,"New value: %s\n", str[i]);
    }
    sprintf( progressOutput + strlen(progressOutput) ,"----------------------\n");

    free(table);
    
}

void deleteDuplicates(char** arr, int length) {
    for(int i = 0; i < length; i++) {
        if(strcmp(arr[i], "0") == 0) continue;
        
        int hasDuplicate = 0;
        for(int j = 0; j < length; j++) {
            if(i != j && strcmp(arr[i], arr[j]) == 0) {
                hasDuplicate = 1;
                strcpy(arr[j], "0");
            }
        }
        
        if(hasDuplicate) {
            strcpy(arr[i], "0");
        }
    }
    
}

int compareArr( char* arr1, char* arr2){
    

    if((strcmp(arr1, "0") ==0) || (strcmp(arr2, "0")==0)) return 0;
    int status = 0;
    for(int i=0; i< numValue;i++){
        
        if(arr1[i] != arr2[i]){
            status++;
            locationSame = i;
        }
        if(status > 1){
            locationSame = -1;
            return 0;
        }
    }
    return 1;
}

// gcc -shared -o string_utils.dll string_utils.c   