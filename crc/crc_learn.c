#include <stdio.h>
#include <string.h>

void xorOp(char *dividend, char *divisor, int pos) {
    for (int i = 0; divisor[i] != '\0'; i++) {
        dividend[i + pos] = (dividend[i + pos] == divisor[i]) ? '0' : '1';
    }
}

void compute(char data[], char gen[], char remainder[]) {
    char temp[100];
    strcpy(temp,data);
    int dlen = strlen(data);
    int glen = strlen(gen);
    for(int i=0;i<glen-1;i++)
        temp[dlen+i]='0';
    temp[dlen+glen-1]='\0';
    for(int i=0;i<=strlen(temp)-glen;i++){
        if(temp[i]=='1'){
            xorOp(temp,gen,i);
        }
    }
    strcpy(remainder,temp+strlen(temp)-glen+1);
}

int main() {
    char data[100], gen[100], remainder[100];
    printf("Enter data bits: ");
    scanf("%s", data);
    printf("Enter generator: ");
    scanf("%s", gen);

    compute(data, gen, remainder);
    printf("Remainder: %s\n", remainder);
    return 0;
}
