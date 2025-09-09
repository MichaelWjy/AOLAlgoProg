#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

//struct untuk menyimpan data
struct datas{
	char location[1000];
	char city[1000];
	long long price;
	int rooms;
	int bathroom;
	int carpark;
	char type[1000];
	char furnish[1000];
};

//declare function 
void searchData(struct datas data[]);
void displayData(struct datas data[]);
void sortData(struct datas data[]);

//declare sturct of array yang digunakan untuk menyimpan data original dan data yang sudah di sort
datas originalData[3950];
datas sortedData[3950];


//function untuk mengisi data dari file ke struct datas
void fillData(FILE *fp)
{
	int count = 0;
	
	char temp[250];
	fscanf(fp, "%[^\n]\n", temp);
	//scan data hingga akhir dan memasukkannya ke array of struct dari originalData
	while(!feof(fp))
	{
		fscanf(fp, "%[^,],%[^,],%lld,%d,%d,%d,%[^,],%[^\n]\n", originalData[count].location, originalData[count].city, &originalData[count].price, &originalData[count].rooms, &originalData[count].bathroom, &originalData[count].carpark, originalData[count].type, originalData[count].furnish);
		count++;
	}
}

//function untuk mengisi array of struct dari sortedData
void fillSortedData(struct datas data[])
{
	int count = 0;
	
	while(data[count].location[0] != '\0')
	{
		sortedData[count] = data[count];
		count++;
	}
}

//function untuk export data kedalam file dengan format .csv
void exportData(struct datas data[])
{
	char fname[101];
	printf("File name: ");
	scanf("%s",&fname);
	FILE *of;
	of=fopen(strcat(fname,".csv"),"w");
	fprintf(of,"LOCATION,CITY,PRICE,ROOMS,BATHROOM,CARPARK,TYPE,FURNISH\n");
	for (int i=0;i<3950 && data[i].location[0] != '\0'; ++i){
		fprintf(of,"%s,%s,%lld,%d,%d,%d,%s,%s\n",data[i].location,data[i].city,data[i].price,data[i].rooms,data[i].bathroom,data[i].carpark,data[i].type,data[i].furnish);
	}
	printf("Data successfully written to file %s!\n",fname);
	fclose(of);
	printf("Press enter to continue...");
	getchar();
	getchar();
	system("cls");
}

//function untuk menampilkan pilihan yang user dapat lakukan terhadap data
void Menu(struct datas data[])
{
	int choice;
	printf("What do you want to do?\n");
	printf("1. Export this data\n");
	printf("2. Sort this data\n");
	printf("3. Search in this data\n");
	printf("4. Back to main menu\n");
	//memastikab pilihan user berada didalam pilihan yang telah ditentukan
	do{
		printf("Your choice : ");
		scanf("%d", &choice);
	}while(choice < 1 || choice > 4);
	
	//memproses data sesuai dengan pilihan user
	switch(choice)
	{
		case 1:
		{
			exportData(data);
			break;
		}
		case 2:
		{
			sortData(data);
			break;
		}
		case 3:
		{
			searchData(data);
			break;
		}
		case 4:
		{
			system("cls");
			break;
		}
	}
}

//function untuk mencari data dalam file
void searchData(struct datas data[])
{
	int count=0;
	
	//menampilkan beberapa pilihan pencarian yang user dapat pilih
	system("cls");
    printf("Search by :\n");
    printf("1. Location\n");
    printf("2. City\n");
    printf("3. Price\n");
    printf("4. Rooms\n");
    printf("5. Bathrooms\n");
    printf("6. Carpark\n");
    printf("7. Type\n");
    printf("8. Furnish\n");
    
    char column[100];
    datas *temp = (datas *)malloc(3950 * sizeof(datas));

    printf("Choose column : ");
    scanf("%s", column);getchar();
    char choose[50];
    int flag=0;
    
    //mencari dan menampilkan data yang ingin user cari
    if(strcmpi(column, "LOCATION") == 0 || strcmp(column, "1") == 0)
	{    	
		printf("What data do you want to find? ");
		scanf("%s",&choose);getchar();
		system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index = 0;
		for(int i = 0; i < 5000 && data[i].location[0] != '\0'; i++)
    	{
    		if(strcmpi(data[i].location, choose) == 0)
    		{
    			flag=1;
    			break;
			}
		}
		if(flag==1){
			for(int i = 0; i < 5000 && data[i].location[0] != '\0'; i++)
    		{
    			if(strcmpi(data[i].location, choose) == 0)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "CITY") == 0 || strcmp(column, "2") == 0)
	{
		printf("What data do you want to find? ");
		scanf("%s",&choose);getchar();
		system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index = 0;
		for(int i = 0; i < 5000 && data[i].city[0] != '\0'; i++)
    	{
    		if(strcmpi(data[i].city, choose) == 0)
    		{
    			flag=1;
			}
		}
		if(flag==1){
			for(int i = 0; i < 5000 && data[i].city[0] != '\0'; i++)
    		{
    			if(strcmpi(data[i].city , choose) == 0)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "PRICE") == 0 || strcmp(column, "3") == 0)
	{
		long long minimumPrice;
		long long maximumPrice;
		printf("ENTER PRICE RANGE \n");
    	printf("Minimum price : ");
    	scanf("%lld", &minimumPrice);
    	printf("Maximum price : ");
    	scanf("%lld", &maximumPrice);
    	system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index=0;
		datas *temp = (datas *)malloc(3950 * sizeof(datas));
		for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    	{
    		if(data[i].price >= minimumPrice && data[i].price <= maximumPrice)
    		{
    			flag=1;
			}
		}
		if(flag==1)
		{
			for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    		{
    			if(data[i].price >= minimumPrice && data[i].price <= maximumPrice)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "ROOMS") == 0 || strcmp(column, "4") == 0)
	{
		int minimumRoom;
		int maximumRoom;
		printf("ENTER ROOM TOTAL \n");
    	printf("Minimum room total : ");
    	scanf("%d", &minimumRoom);
    	printf("Maximum room total : ");
    	scanf("%d", &maximumRoom);
    	system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index=0;
		datas *temp = (datas *)malloc(3950 * sizeof(datas));
		for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    	{
    		if(data[i].rooms >= minimumRoom && data[i].rooms <= maximumRoom)
    		{
    			flag=1;
			}
		}
		if(flag==1)
		{
			for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    		{
    			if(data[i].rooms >= minimumRoom && data[i].rooms <= maximumRoom)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "BATHROOMS") == 0 || strcmp(column, "5") == 0)
	{
		int minimumBathr;
		int maximumBathr;
		printf("ENTER BATHROOM TOTAL \n");
    	printf("Minimum Bathrooms total : ");
    	scanf("%d", &minimumBathr);
    	printf("Maximum room total : ");
    	scanf("%d", &maximumBathr);
    	system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index=0;
		datas *temp = (datas *)malloc(3950 * sizeof(datas));
		for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    	{
    		if(data[i].bathroom >= minimumBathr && data[i].bathroom <= maximumBathr)
    		{
    			flag=1;
			}
		}
		if(flag==1)
		{
			for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    		{
    			if(data[i].bathroom >= minimumBathr && data[i].bathroom <= maximumBathr)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "CARPARK") == 0 || strcmp(column, "6") == 0)
	{
		int minimumCp;
		int maximumCp;
		printf("ENTER CARPARK TOTAL \n");
    	printf("Minimum Carpark total : ");
    	scanf("%d", &minimumCp);
    	printf("Maximum Carpark total : ");
    	scanf("%d", &maximumCp);
    	system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index=0;
		datas *temp = (datas *)malloc(3950 * sizeof(datas));
		for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    	{
    		if(data[i].carpark >= minimumCp && data[i].carpark <= maximumCp)
    		{
    			flag=1;
			}
		}
		if(flag==1)
		{
			for(int i = 0; i < 5000 && data[i].location[0] != '\0'; ++i)
    		{
    			if(data[i].carpark >= minimumCp && data[i].carpark <= maximumCp)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "TYPE") == 0 || strcmp(column, "7") == 0)
	{
		printf("What data do you want to find? ");
		scanf("%s",&choose);getchar();
		system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index = 0;
		for(int i = 0; i < 5000 && data[i].type[0] != '\0'; i++)
    	{
    		if(strcmpi(data[i].type, choose) == 0)
    		{
    			flag=1;
			}
		}
		if(flag==1){
			for(int i = 0; i < 5000 && data[i].type[0] != '\0'; i++)
    		{
    			if(strcmpi(data[i].type, choose) == 0)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}else if(strcmpi(column, "FURNISH") == 0 || strcmp(column, "8") == 0)
	{
		printf("What data do you want to find? ");
		scanf("%s",&choose);getchar();
		system("cls");
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		int index = 0;
		for(int i = 0; i < 5000 && data[i].furnish[0] != '\0'; i++)
    	{
    		if(strcmpi(data[i].furnish, choose) == 0)
    		{
    			flag=1;
			}
		}
		if(flag==1){
			for(int i = 0; i < 5000 && data[i].furnish[0] != '\0'; i++)
    		{
    			if(strcmpi(data[i].furnish, choose) == 0)
    			{
    				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", data[i].location, data[i].city, data[i].price, data[i].rooms, data[i].bathroom, data[i].carpark, data[i].type, data[i].furnish);
					temp[index] = data[i];
					index++;
				}
			}
		}
		else
		{
			system("cls");
			printf("Data not found!\n\n");
			printf("Press enter to continue...");
			getchar();
			system("cls");
			return;
		}
		Menu(temp);	
	}
		
}

//function merge untuk function mergeSort dengan switcher yang akan digunakan sesuai dengan input user
void merge(struct datas sortedData[], int l, int mid, int r, int switcher)
{
	int n1 = mid - l + 1;
	int n2 = r - mid;
	
	datas *left = (datas *)malloc(n1 * sizeof(struct datas));
	datas *right = (datas *)malloc(n2 * sizeof(struct datas));

	
	for(int i = 0; i < n1; i++)
	{
		left[i] = sortedData[l + i];
	}
	
	for(int j = 0; j < n2; j++)
	{
		right[j] = sortedData[mid + 1 + j];
	}
	
	int i = 0, j = 0, k = l;
	
	while(i < n1 && j < n2)
	{
		switch(switcher)
		{
			case 1:
			{
				if(strcmp(left[i].location, right[j].location) <= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 10:
			{
				if(strcmp(left[i].location, right[j].location) >= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 2:
			{
				if(strcmp(left[i].city, right[j].city) <= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 20:
			{
				if(strcmp(left[i].city, right[j].city) >= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}	
			case 3:
			{
				if(left[i].price <= right[j].price)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 30:
			{
				if(left[i].price >= right[j].price)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}	
			case 4:
			{
				if(left[i].rooms <= right[j].rooms)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 40:
			{
				if(left[i].rooms >= right[j].rooms)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}	
			case 5:
			{
				if(left[i].bathroom <= right[j].bathroom)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 50:
			{
				if(left[i].bathroom >= right[j].bathroom)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 6:
			{
				if(left[i].carpark <= right[j].carpark)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 60:
			{
				if(left[i].carpark >= right[j].carpark)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 7:
			{
				if(strcmp(left[i].type, right[j].type) <= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 70:
			{
				if(strcmp(left[i].type, right[j].type) >= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 8:
			{
				if(strcmp(left[i].furnish, right[j].furnish) <= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}
			case 80:
			{
				if(strcmp(left[i].furnish, right[j].furnish) >= 0)
				{
					sortedData[k] = left[i];
					i++;
				}
				else
				{
					sortedData[k] = right[j];
					j++;
				}
				k++;
				break;
			}	
		}
	}
	
	while(i < n1)
	{
		sortedData[k] = left[i];
		i++;
		k++;
	}
	
	while(j < n2)
	{
		sortedData[k] = right[j];
		j++;
		k++;
	}
	free(left);
	free(right);
}

//function untuk mengurutkan data 
void mergeSort(struct datas data[], int l, int r, int switcher)
{
	if(l < r)
	{
		int mid = l + (r - l) / 2;
		
		mergeSort(data, l, mid, switcher);
		mergeSort(data, mid + 1, r, switcher);
		
		merge(data, l, mid, r, switcher);
	}
}

//function untuk mengosongkan array of struct dari sortedData
void cleanSortedData()
{
	for(int i = 0; i < 3950; i++)
	{
		strcpy(sortedData[i].location, "");
		strcpy(sortedData[i].city, "");
		sortedData[i].price = 0;
		sortedData[i].rooms = 0;
		sortedData[i].bathroom = 0;
		sortedData[i].carpark = 0;
		strcpy(sortedData[i].type, "");
		strcpy(sortedData[i].furnish, "");
	}
}

//function untuk mengurutkan data sesuai dengan pilihan user
void sortData(struct datas data[])
{
	//menampilkan pilihan yang user dalam pilih untuk diurutkan
    char column[100];
	system("cls");
	printf("Sort by :\n");
	printf("1. Location\n");
    printf("2. City\n");
    printf("3. Price\n");
    printf("4. Rooms\n");
    printf("5. Bathrooms\n");
    printf("6. Carpark\n");
    printf("7. Type\n");
    printf("8. Furnish\n");
    printf("Choose column : ");
    scanf("%s", column);
    
    //untuk mengosongkan array of struct dari sortedData
    cleanSortedData();
    //untuk mengisi array of struct dari sortedData
    fillSortedData(data);
    
    //untuk menghitung size data 
    int size_of_data = 0;
    for(int i = 0; i < 3950 && sortedData[i].location[0] != '\0'; i++)
    {
    	size_of_data++;
	}
	//memproses pengurutan sesuai dengan pilihan user
    if(strcmpi(column, "LOCATION") == 0 || strcmp(column, "1") == 0)
    {
    	int switcher = 1;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
		
    	if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 1;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 10;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
    else if(strcmpi(column, "CITY") == 0 || strcmp(column, "2") == 0)
    {
    	int switcher = 2;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
		
    	if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 2;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 20;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
    else if(strcmp(column, "PRICE") == 0 || strcmp(column, "3") == 0)
    {
    	int switcher = 3;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
    	
		if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 3;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 30;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
	else if(strcmp(column, "ROOMS") == 0 || strcmp(column, "4") == 0)
    {
    	int switcher = 4;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
    	
		if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 4;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 40;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
	else if(strcmp(column, "BATHROOMS") == 0 || strcmp(column, "5") == 0)
    {
    	int switcher = 5;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
    	
		if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 5;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 50;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
	else if(strcmp(column, "CARPARK") == 0 || strcmp(column, "6") == 0)
    {
    	int switcher = 6;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
    	
		if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 6;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 60;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
    else if(strcmp(column, "TYPE") == 0 || strcmp(column, "7") == 0)
    {
    	int switcher = 7;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
    	
		if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 7;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 70;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
	else if(strcmp(column, "FURNISH") == 0 || strcmp(column, "8") == 0)
    {
    	int switcher = 8;
    	char user_choice[100];
    	
    	printf("Order :\n");
    	printf("1. Ascending\n");
    	printf("2. Descending\n");
    	printf("Your choice : ");
    	scanf("%s", user_choice);
    	
		if(strcmpi(user_choice, "1") == 0 || strcmpi(user_choice, "asc") == 0 || strcmp(user_choice, "ascending") == 0)
    	{
    		switcher = 8;
		}
		else if(strcmpi(user_choice, "2") == 0 || strcmpi(user_choice, "dsc") == 0 || strcmpi(user_choice, "descending") == 0)
		{
			switcher = 80;
		}
		
    	mergeSort(sortedData, 0, size_of_data - 1, switcher);
    	displayData(sortedData);
	}
}

//function untuk menampilkan data 
void displayData(struct datas data[])
{
	system("cls");
	
	int rows;
	int count = 0;
	int choice;
	
   //untuk menghitung jumlah data
	int size = 0;
	while(data[size].location[0] != '\0')
	{
		size++;
	}
	
	
	//melakukan pengecekan apakah array of struct dari sortedData sudah terisi
	if(sortedData[0].location[0] != '\0')
	{
		printf("Data found. Detail of data:\n");
		printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
		for(int i = 0; i < 5000 && sortedData[i].location[0] != '\0'; i++)
		{
			printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n",sortedData[i].location, sortedData[i].city, sortedData[i].price, sortedData[i].rooms, sortedData[i].bathroom, sortedData[i].carpark, sortedData[i].type, sortedData[i].furnish);
		}
		printf("What do you want to display?\n");
		printf("1. Original Data\n");
		printf("2. Sorted Data\n");
		printf("Your choice : ");
		scanf("%d", &choice);
	}
	
	//meminta input dari user untuk menentukan banyaknya baris yang ingin user tampilkan
	do{
		printf("Number of rows to display (1 - %d): ", size);
		scanf("%d", &rows);getchar();
	}while(rows < 1 || rows>size);
	
	printf("%-27s %-13s %-12s %-10s %-10s %-10s %-15s %-10s\n","LOCATION","CITY","PRICE","ROOMS","BATHROOMS","CARPARK","TYPE","FURNISH");
	
	datas *temp = (datas *)malloc(rows * sizeof(datas));
	
	switch(choice)
	{
		case 1:
		{
			while(count < rows && originalData[count].location[0] != '\0')
			{
				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n", originalData[count].location, originalData[count].city, originalData[count].price, originalData[count].rooms, originalData[count].bathroom, originalData[count].carpark, originalData[count].type, originalData[count].furnish);
				temp[count] = originalData[count];
				count++;
			}
			break;
		}
		case 2:
		{
			while(count < rows && sortedData[count].location[0] != '\0')
			{
				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n",sortedData[count].location, sortedData[count].city, sortedData[count].price, sortedData[count].rooms, sortedData[count].bathroom, sortedData[count].carpark, sortedData[count].type, sortedData[count].furnish);
				temp[count] = sortedData[count];
				count++;
			}
			break;
		}
		default:
			while(count < rows && data[count].location[0] != '\0')
			{
				printf("%-27s %-13s %-12lld %-10d %-10d %-10d %-15s %-10s\n",data[count].location, data[count].city, data[count].price, data[count].rooms, data[count].bathroom, data[count].carpark, data[count].type, data[count].furnish);
				temp[count] = data[count];
				count++;
			}
			break;
	}
	Menu(temp);
}



int main()
{
	FILE *fp;
	//membuka dan membaca file	
	fp = fopen("file.csv", "r");
	
	while(fp == NULL)
	{
		char fileName[1000];
		printf("Enter the file name : ");
		scanf("%[^\n]", fileName);getchar();
		fp = fopen(fileName, "r");
		system("cls");
	}
	
	//untuk scanning file 
	fillData(fp);
	//close file
	fclose(fp);
	//infinite loop untuk menampilkan menu 
	while(1)
	{
		int choice;
		printf("What do you want to do?\n");
		printf("1. Display data\n");
		printf("2. Search data\n");
		printf("3. Sort data\n");
		printf("4. Export data\n");
		printf("5. Exit\n");
		printf("Your choice : ");
		scanf("%d", &choice);
		
		//memproses pilihan user
		switch(choice)
		{
			case 1:
			{
				//menampilkan data dengan menggunakan function displayData
				displayData(originalData);
				break;
			}
			
			case 2:
			{
				//mecaro data dengan menggunakan function searchData
				searchData(originalData);
				break;
			}
			
			case 3:
			{
				//mengurutkan data dengan menggunakan function sortData
				sortData(originalData);
				break;
			}
			case 4:
			{
				//mengexport data kedalamm file baru dengan format file dalam bentuk .csv
				exportData(originalData);
				break;
			}
				
			case 5:
			{	//untuk keluar dari program dan mengentikan infinite loop
				system("cls");
				printf("Good Bye!\n");
				return 0;
				break;
			}
			default:
			{	//untuk memastikan user melakukan input sesuai dengan pilihan yang sudah ditentukan 
				system("cls");
				printf("Please choose between 1 - 5!\n"); 
				break;
			}
		}
	}
	return 0;
}


