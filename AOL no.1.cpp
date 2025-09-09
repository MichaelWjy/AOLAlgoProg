#include<stdio.h>
#include<string.h>
#include <stdlib.h>

int main(){
	
	//infinite looping untuk melakukan sorting 
	while(1){
	char string[101];
	char baru[110];
	
	//meminta input dari user
	printf("Input text : ");
		scanf("%[^\n]", string);
		int i;
		int length = strlen(string);
		
		//reverse dan convert text yang user input
		for(i = 0; i < length; i++){
			if(string[length - 1 - i] >= 'A' && string[length - 1 - i] <= 'Z'){
				string[length - 1 - i] += 32;
			}
			else if(string[length - 1 - i] >= 'a' && string[length - 1 - i] <= 'z'){
				string[length - 1 - i] -= 32;
			}
			baru[i] = string[length - 1 - i];
		}
		baru[length] = '\0';
		
		//menampilkan text yang sudah di convert
		printf("Converted text : %s\n", baru);
		char order[10];
		
		//meminta input dari user apakah ingin melakukan convert lagi
		printf("Convert again? (Y/N) : ");
		scanf("%s", order);getchar();
		
		//mengecek jawaban dari user
		if(order[0] == 'Y' || order[0] == 'y'){
		
			//tampilan console sebelumnya akan dihapus dan menjalankan program kembali dari awal
			system("cls");
		}
		else{
		
			//tampilan console sebelumnya akan dihapus dan user akan keluar dari program 
			system("cls");
			printf("Good Bye!\n");
			return 0;
		}
	}

	return 0;
}
