#include<iostream>
#include<cstring>
#include<cctype>
#include<fstream>
using namespace std;

string to_lower(string name){
	int len = name.length();
	for(int i = 0 ; i < len ; i++)
	tolower(name[i]);
	return name;
}

struct Trip {
	string name;
	string startDate; // DD-MM-YYYY
	string endDate; // DD-MM-YYYY
	
	int destinationCount;
	string* destinations;
	int* destinationCost;
	
	int packingCount;
	string* packingList;
	bool* packed;
	
	int totalBudget;
	int estimatedCost;
};

Trip* trips=nullptr;
int tripCount=0;

//Trip
void addTrip() {
	Trip* temp=new Trip[tripCount+1];
	for(int i=0;i<tripCount;i++)
		temp[i]=trips[i];
		
	delete []trips;
	trips=temp;
	
	cin.ignore();
	cout<<"Enter Name of the Trip: ";
	getline(cin,trips[tripCount].name);
	cout<<"Enter Starting Date (DD-MM-YYYY): ";
	cin>>trips[tripCount].startDate;
	cout<<"Enter Ending Date (DD-MM-YYYY): ";
	cin>>trips[tripCount].endDate;
	cout<<"Enter Total Budget: ";
	cin>>trips[tripCount].totalBudget;
	trips[tripCount].destinations=nullptr;
	trips[tripCount].destinationCost=nullptr;
	trips[tripCount].packingList=nullptr;
	trips[tripCount].packed=nullptr;
	trips[tripCount].destinationCount=trips[tripCount].packingCount=trips[tripCount].estimatedCost=0;
	tripCount++;
}

void removeTrip(int removeIndex){
	if(removeIndex < 0 || removeIndex >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
    delete [] trips[removeIndex].destinations;
    delete [] trips[removeIndex].destinationCost;
    delete [] trips[removeIndex].packed;
    delete [] trips[removeIndex].packingList;
    
    Trip* temp=new Trip[tripCount-1];
    int idx=0;
	for(int i=0;i<tripCount;i++){
		if(i==removeIndex)
			continue;
		temp[idx++]=trips[i];
	}
	
	delete []trips;
	trips=temp;
	tripCount--;
}

void editTrip(int editIndex){
	if(editIndex < 0 || editIndex >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
    while(true){
    	int choice;
	    cout<<"Enter your choice:\n";
	    cout<<"1. Trip Name\n";
	    cout<<"2. Starting Date\n";
	    cout<<"3. Ending Date\n";
		cout<<"4. Budget\n";
		cout<<"0. Back\n";
		cin>>choice;
		cin.ignore();
		if(choice == 1){
			cout<<"Enter New Trip Name:\n";
			getline(cin,trips[editIndex].name);
		}
		else if(choice == 2){
			cout<<"Enter New Starting Date (DD-MM-YYYY):\n";
			cin>>trips[editIndex].startDate;
		}
		else if(choice == 3){
			cout<<"Enter New Ending Date (DD-MM-YYYY):\n";
			cin>>trips[editIndex].endDate;
		}
		else if(choice == 4){
			cout<<"Enter New Budget:\n";
			cin>>trips[editIndex].totalBudget;
		}
		else if(choice == 0)
			break;
		else
			cout<<"Wrong Choice.\n";
	}
}

void displayTrip(int displayIndex){
	if(displayIndex < 0 || displayIndex >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
    cout<<"Trip Name: "<<trips[displayIndex].name<<endl;
    cout<<"Start Date: "<<trips[displayIndex].startDate<<endl;
    cout<<"End Date: "<<trips[displayIndex].endDate<<endl;
    cout<<"Budget: "<<trips[displayIndex].totalBudget<<endl;
    cout<<"Estimated Cost: "<<trips[displayIndex].estimatedCost<<endl;
    cout<<"Destinations:\n";
    for(int i=0;i<trips[displayIndex].destinationCount;i++)
    	cout<<i+1<<". "<<trips[displayIndex].destinations[i]<<" ("<<trips[displayIndex].destinationCost[i]<<")"<<endl;
    cout<<"Packing Items:\n";
    for(int i=0;i<trips[displayIndex].packingCount;i++){
    	cout<<i+1<<". "<<trips[displayIndex].packingList[i]<<" (";
    	if(trips[displayIndex].packed[i])
    		cout<<"Packed)\n";
    	else
    		cout<<"Not Packed Yet)\n";
    }
}

void listAllTrips(){
	for(int i = 0 ; i < tripCount ; i++)
		cout << i + 1 << ". "<< "Trip Name : " << trips[i].name << '\t' << "Trip's Start Date & End Date : " << trips[i].startDate << " to " << trips[i].endDate
		<< '\t' << "Trip's Estimated Cost : " << trips[i].estimatedCost << '\t' << "Trip's Total Budget : " << trips[i].totalBudget << "\n\n";
}

void searchTripByName(){ 
	cout<<"Enter Name of the Trip: ";
	string searchName;
	cin.ignore();
	getline(cin,searchName);
	bool found=false;
	for(int i=0;i<tripCount;i++)
		if( to_lower(trips[i].name ).find( to_lower(searchName) ) != string::npos){
			displayTrip(i);
			found=true;
		}
	if(!found)
		cout<<"Trip not found.\n";	
}

void calculateEstimatedCost(int index){
	trips[index].estimatedCost=0;
	for(int i=0;i<trips[index].destinationCount;i++)
		trips[index].estimatedCost+=trips[index].destinationCost[i];
}

bool isWithinBudget(int index){
	return trips[index].estimatedCost <= trips[index].totalBudget;
}

//Destination
void addDestination(int tripIdx) {
	if(tripIdx< 0 || tripIdx >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
	string* temp=new string[trips[tripIdx].destinationCount+1];
    int idx=0;
	for(int i=0;i<trips[tripIdx].destinationCount;i++)
		temp[idx++]=trips[tripIdx].destinations[i];

	cout<<"Enter Name of the Destination: ";
	getline(cin,temp[idx]);

	int* temp1=new int[trips[tripIdx].destinationCount+1];
    int idx1=0;
	for(int i=0;i<trips[tripIdx].destinationCount;i++)
		temp1[idx1++]=trips[tripIdx].destinationCost[i];

	cout<<"Enter Cost: ";
	cin>>temp1[idx1];
	trips[tripIdx].destinationCount++;

	delete []trips[tripIdx].destinations;
	trips[tripIdx].destinations=temp;

	delete []trips[tripIdx].destinationCost;
	trips[tripIdx].destinationCost=temp1;

	cout << "Destination added Successfully!\n\n";
	calculateEstimatedCost(tripIdx);
}

void removeDestination(int tripIndex){
	if(tripIndex< 0 || tripIndex >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
	int DestIndex;
	cout<<"Enter the destination number which you want to remove: ";
	cin>>DestIndex;
	DestIndex-=1;
	if(DestIndex < 0 || DestIndex >= trips[tripIndex].destinationCount ){
        cout << "Invalid index!\n";
        return;
    }
    
    string* temp=new string[trips[tripIndex].destinationCount-1];
	int* temp1= new int[trips[tripIndex].destinationCount-1];
    int idx=0,idx1=0;
	for(int i=0;i<trips[tripIndex].destinationCount;i++){
		if(i==DestIndex)
			continue;
		temp[idx++]=trips[tripIndex].destinations[i];
		temp1[idx1++]=trips[tripIndex].destinationCost[i];
	}
	
	delete []trips[tripIndex].destinations;
	delete []trips[tripIndex].destinationCost;
	trips[tripIndex].destinations=temp;
	trips[tripIndex].destinationCost=temp1;
	trips[tripIndex].destinationCount--;
	calculateEstimatedCost(tripIndex);
}

void editDestination(int tripIdx){
	if(tripIdx < 0 || tripIdx >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
	int editIndex;
	cout<<"Enter the destination you want to edit: ";
	cin>>editIndex;
	editIndex-=1;
	if(editIndex < 0 || editIndex >= trips[tripIdx].destinationCount){
        cout << "Invalid index!\n";
        return;
    }
    while(true){
    	int choice;
	    cout<<"Enter your choice:\n";
	    cout<<"1. Destination Name\n";
	    cout<<"2. Destination Cost\n";
		cout<<"0. Back\n";
		cin>>choice;
		cin.ignore();
		if(choice == 1){
			cout<<"Enter New Destination Name:\n";
			getline(cin,trips[tripIdx].destinations[editIndex]);
		}
		else if(choice == 2){
			cout<<"Enter New Destination Cost:\n";
			cin>>trips[tripIdx].destinationCost[editIndex];
			calculateEstimatedCost(tripIdx);
		}
		else if(choice == 0)
			break;
		else
			cout<<"Wrong Choice.\n";
	}
}

void displayDestinations(int tripIdx){
	if(trips[tripIdx].destinationCount == 0){
		cout << "No Destinations!\n";
		return;
	}
	
	if(tripIdx < 0 || tripIdx >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
	for(int i=0;i<trips[tripIdx].destinationCount;i++)
	{
    	cout << i + 1 << ". Destination Name: " << trips[tripIdx].destinations[i] << '\t' << "Destination Cost: " << trips[tripIdx].destinationCost[i] << endl;
	}
}

void searchDestinationByName(int tripIdx){ 
	if(tripIdx < 0 || tripIdx >= tripCount){
        cout << "Invalid index!\n";
        return;
    }
	cout<<"Enter Name of the Destination: ";
	string searchName;
	cin.ignore();
	getline(cin,searchName);
	bool found=false;
	for(int i=0;i<trips[tripIdx].destinationCount;i++)
		if( to_lower( trips[tripIdx].destinations[i] ).find(to_lower( searchName ) ) != string::npos){
		cout << i + 1 << ". Destination Name: " << trips[tripIdx].destinations[i] << '\t' << "Destination Cost: " << trips[tripIdx].destinationCost[i] << endl;
			found=true;
		}
	if(!found)
		cout<<"Destination not found.\n";	
}

void findCheapestDestination(int tripIdx) {
    if (tripIdx < 0 || tripIdx >= tripCount) {
        cout << "Invalid trip index!\n";
        return;
    }
    
    if (trips[tripIdx].destinationCount == 0) {
        cout << "No destinations available to find the cheapest one.\n";
        return;
    }

    int minCost = trips[tripIdx].destinationCost[0];
    int cheapestIndex = 0;

    for (int i = 1; i < trips[tripIdx].destinationCount; i++) {
        if (trips[tripIdx].destinationCost[i] < minCost) {
            minCost = trips[tripIdx].destinationCost[i];
            cheapestIndex = i;
        }
    }

    cout << "Cheapest Destination: " << trips[tripIdx].destinations[cheapestIndex] << endl;
    cout << "Cost: " << minCost << endl;
}

void findMostExpensiveDestination(int tripIdx) {
    if (tripIdx < 0 || tripIdx >= tripCount) {
        cout << "Invalid trip index!\n";
        return;
    }
    
    if (trips[tripIdx].destinationCount == 0) {
        cout << "No destinations available to find the cheapest one.\n";
        return;
    }

    int maxCost = trips[tripIdx].destinationCost[0];
    int MostExpensiveIndex = 0;

    for (int i = 1; i < trips[tripIdx].destinationCount; i++) {
        if (trips[tripIdx].destinationCost[i] > maxCost) {
            maxCost = trips[tripIdx].destinationCost[i];
            MostExpensiveIndex = i;
        }
    }

    cout << "Most Expensive Destination: " << trips[tripIdx].destinations[MostExpensiveIndex] << endl;
    cout << "Cost: " << maxCost << endl;
}

void displayDestinationsMenu()
{
	listAllTrips();
	cout<<"Enter the Trip in which you want to make changes:  ";
	int tripIdx;
	cin>>tripIdx;
	if(tripIdx < 1 || tripIdx > tripCount){
        cout << "Invalid index!\n";
        return;
    }
	tripIdx-=1;
	int choice;
	while(true){
	cout<<"Enter your choice:\n";
	cout<<"1. Add Destination \n";
	cout<<"2. Remove Destination \n";
	cout<<"3. Edit Destination \n";
	cout<<"4. Display All Destinations \n";
	cout<<"5. Search a Destination By Name \n";
	cout<<"6. Find Most Cheapest Destination \n";
	cout<<"7. Find Most Expensive Destination \n";
	cout<<"0. Back\n";
	cin>>choice;
	cin.ignore();
		if(choice == 1){
			addDestination(tripIdx);
		}
		else if(choice == 2){
			displayDestinations(tripIdx);
			removeDestination(tripIdx);
		}
		else if(choice == 3){
			displayDestinations(tripIdx);
			editDestination(tripIdx);
		}
		else if(choice == 4){
			displayDestinations(tripIdx);
		}
		else if(choice == 5){
			searchDestinationByName(tripIdx);
		}
		else if(choice == 6){
			findCheapestDestination(tripIdx);
		}
		else if(choice == 7){
			findMostExpensiveDestination(tripIdx);
		}
		else if(choice == 0)
			break;
		else
			cout<<"Wrong Choice.\n";
	}
}

//packaging
void addPackingItem(int packingIndex){
	
	string item;
	cout << "Enter Item to Add : ";
	getline(cin,item);
	
	int newPackingCount = trips[packingIndex].packingCount + 1;
	string* temp1 = new string [newPackingCount];
	bool* temp2 = new bool [newPackingCount];
	
	for(int i = 0 ; i < trips[packingIndex].packingCount ; i++){
	temp1[i] = trips[packingIndex].packingList[i];
	temp2[i] = trips[packingIndex].packed[i];
	}
	temp1[trips[packingIndex].packingCount] = item;
	temp2[trips[packingIndex].packingCount] = false;
	
	delete[]trips[packingIndex].packingList;
	delete[]trips[packingIndex].packed;
	
	trips[packingIndex].packingList = temp1;
	trips[packingIndex].packed = temp2;
	trips[packingIndex].packingCount = newPackingCount;
	cout << "Packing Item added successfully!\n\n";
}

void removePackingItem(int packingIndex){
	if(trips[packingIndex].packingCount == 0){
		cout << "No Items to Remove\n";
		return;
	}
	
	int removeIndex;
	cout << "Enter Item Number to Remove : ";
	cin >> removeIndex;
	removeIndex--;
	
	if(removeIndex < 0 || removeIndex >= trips[packingIndex].packingCount){
		cout << "Invalid Index!\n";
		return;
		}
	
	int newPackingCount = trips[packingIndex].packingCount - 1;
	string* temp1 = new string [newPackingCount];
	bool* temp2 = new bool [newPackingCount];
	
	int idx = 0;
	for(int i = 0 ; i < trips[packingIndex].packingCount ; i++){
	if(i == removeIndex)	continue;
	temp1[idx] = trips[packingIndex].packingList[i];
	temp2[idx] = trips[packingIndex].packed[i];
	idx++;
	}
	delete[]trips[packingIndex].packingList;
	delete[]trips[packingIndex].packed;
	
	trips[packingIndex].packingList = temp1;
	trips[packingIndex].packed = temp2;
	trips[packingIndex].packingCount = newPackingCount;
	
	cout << "Packing Item removed successfully!\n";
}

void markPacked(int packingIndex){
	
	int markIndex;
	cout << "Which Item you want to mark as Packed?\n";
	for(int i = 0 ; i < trips[packingIndex].packingCount ; i++)
	cout << i+1 << ". " << trips[packingIndex].packingList[i] << '\n';
	cin >> markIndex;
	markIndex--;
	
	if(markIndex < 0 || markIndex >= trips[packingIndex].packingCount){
		cout << "Invalid Index!\n";
		return;
	}
	
	if(trips[packingIndex].packed[markIndex] == true){
		cout << "Item Already Packed\n";
		return;
	}
	else{
		trips[packingIndex].packed[markIndex] = true;
	}
	cout << "Item Marked Successfully!\n\n";
}

void specificPackingList(int packingIndex){
		if(trips[packingIndex].packingCount == 0){
			cout << "No Items Packed!\n\n";
			return;
		}
		
		for(int i = 0 ; i < trips[packingIndex].packingCount ; i++){
		cout << i + 1 << ". " << trips[packingIndex].packingList[i];
		if(trips[packingIndex].packed[i])	cout << "\tPacked\n";
		else								cout << "\tNot Packed\n";
		cout << '\n';
		}
}

void packingMenu(){
	int tripIndex;
	if(tripCount == 0){
		cout << "No Trips To Manage!\n";
		return;
	}
	
	listAllTrips();
	cout << "Which Trip You Want to Modify?\n";
	cin >> tripIndex;
	tripIndex--;
	
    if(tripIndex < 0 || tripIndex >= tripCount){
        cout << "Invalid Trip Index!\n";
        return;
    }
	
	specificPackingList(tripIndex);
	int choice;
	while(true){
		cout << "Enter your choice:\n";
		    cout <<"1. Add Packing Item\n";
		    cout <<"2. Remove Packing Item\n";
		    cout <<"3. Mark Item as Packed\n";
			cout <<"4. View Packing Lists\n";
			cout <<"0. Back\n";
		cin >> choice;
		
	
		if(choice == 1)	{
			cin.ignore();
		addPackingItem(tripIndex);
		}
		else if(choice == 2){ 		specificPackingList(tripIndex);   removePackingItem(tripIndex);	}
		else if(choice == 3){		specificPackingList(tripIndex);   markPacked(tripIndex); 			}
		else if(choice == 4)		specificPackingList(tripIndex);
		else if(choice == 0) 		break;
		else					{	cout << "Invalid Choice!\n";	break;	}
	}
}

//File Handling

void saveToTextFile(ofstream& fout){
	fout << tripCount << '\n';
	for(int i = 0 ; i < tripCount ; i++){
		
		fout << trips[i].name << '\n' << trips[i].startDate << '\n' <<  trips[i].endDate << '\n' << trips[i].totalBudget << '\n' << trips[i].estimatedCost << '\n';
		
		fout << trips[i].destinationCount << '\n';
		for(int j = 0 ; j < trips[i].destinationCount ; j++)
			fout << trips[i].destinations[j] << '\n' << trips[i].destinationCost[j] << '\n';

		fout << trips[i].packingCount << '\n';
		for(int k = 0 ; k < trips[i].packingCount ; k++){
		fout << trips[i].packingList[k] << '\n';
		if(trips[i].packed[k])		fout << "Packed\n";
		else 						fout << "Not Packed\n";
		}
		fout << "\n";
	}
}

void loadFromTextFile(ifstream& fin){
	for(int i = 0; i < tripCount; i++) {
    delete[] trips[i].destinations;
    delete[] trips[i].destinationCost;
    delete[] trips[i].packingList;
    delete[] trips[i].packed;
	}
	delete[] trips;
	
	 fin >> tripCount;
     fin.ignore(); 
     trips = new Trip[tripCount];

    for(int i = 0 ; i < tripCount ; i++){
        getline(fin, trips[i].name);
        getline(fin, trips[i].startDate);
        getline(fin, trips[i].endDate);
       	fin >>  trips[i].totalBudget;
       	fin >> 	trips[i].estimatedCost;

        fin >> 	trips[i].destinationCount;
        fin.ignore();
        trips[i].destinations = new string[trips[i].destinationCount];
        trips[i].destinationCost = new int[trips[i].destinationCount];
        for(int j = 0; j < trips[i].destinationCount; j++){
            getline(fin, trips[i].destinations[j]);
            fin >> trips[i].destinationCost[j];
            fin.ignore();
        }

        fin >> trips[i].packingCount;
        fin.ignore();
        trips[i].packingList = new string[trips[i].packingCount];
        trips[i].packed = new bool[trips[i].packingCount];
        for(int k = 0; k < trips[i].packingCount; k++){
            getline(fin, trips[i].packingList[k]);
            string packMsg;
            getline(fin, packMsg);
           	if(packMsg == "Packed")			trips[i].packed[k] = true;
           	else							trips[i].packed[k] = false;
        }
        string blank;
        getline(fin,blank);
    }
}

void saveToBinaryFile(ofstream& fout){
	int len;
	fout.write( (char*)&tripCount,sizeof(tripCount) );
	
	for(int i = 0 ; i < tripCount ; i++){
	len = trips[i].name.length();
	fout.write( (char*)&len, sizeof(len) );
	fout.write( &trips[i].name[0], len );
	
	len = trips[i].startDate.length();
	fout.write( (char*)&len, sizeof(len) );
	fout.write( &trips[i].startDate[0] , len);
	
	len = trips[i].endDate.length();
	fout.write( (char*)&len, sizeof(len) );
	fout.write( &trips[i].endDate[0] , len);

	fout.write( (char*)&trips[i].totalBudget, sizeof(trips[i].totalBudget) );
	fout.write( (char*)&trips[i].estimatedCost, sizeof(trips[i].estimatedCost) );
	
	fout.write( (char*)&trips[i].destinationCount, sizeof(trips[i].destinationCount) );
	for(int j = 0 ; j < trips[i].destinationCount ; j++){
		
	len = trips[i].destinations[j].length();
	fout.write( (char*)&len , sizeof(len) );
	fout.write( &trips[i].destinations[j][0], len );
	
	fout.write( (char*)&trips[i].destinationCost[j] , sizeof(trips[i].destinationCost[j]) );
	}
	
	fout.write( (char*)&trips[i].packingCount, sizeof(trips[i].packingCount) );
	for(int k = 0 ; k < trips[i].packingCount ; k++){
		len = trips[i].packingList[k].length();
		fout.write( (char*)&len, sizeof(len) );
		fout.write( &trips[i].packingList[k][0] , len);
		
		fout.write( (char*)&trips[i].packed[k] , sizeof(trips[i].packed[k]) );
		}
	}	
}

void loadFromBinaryFile(ifstream& fin){
	for(int i = 0; i < tripCount; i++) {
    delete[] trips[i].destinations;
    delete[] trips[i].destinationCost;
    delete[] trips[i].packingList;
    delete[] trips[i].packed;
	}
	
	delete[] trips;
	int len;
	fin.read( (char*)&tripCount , sizeof(tripCount) );
	trips = new Trip[tripCount];
	
	for(int i = 0 ; i < tripCount ; i++){
	fin.read( (char*)&len , sizeof(len) );
	trips[i].name.resize(len);
	fin.read( &trips[i].name[0], len );
	
	fin.read( (char*)&len, sizeof(len) );
	trips[i].startDate.resize(len);
	fin.read( &trips[i].startDate[0] , len);
	
	fin.read( (char*)&len, sizeof(len) );
	trips[i].endDate.resize(len);
	fin.read( &trips[i].endDate[0] , len);

	fin.read( (char*)&trips[i].totalBudget, sizeof(trips[i].totalBudget) );
	fin.read( (char*)&trips[i].estimatedCost, sizeof(trips[i].estimatedCost) );
	
	fin.read( (char*)&trips[i].destinationCount, sizeof(trips[i].destinationCount) );
	trips[i].destinations = new string [trips[i].destinationCount];
	trips[i].destinationCost = new int [trips[i].destinationCount];
	
	for(int j = 0 ; j < trips[i].destinationCount ; j++){
	fin.read( (char*)&len , sizeof(len) );
	trips[i].destinations[j].resize(len);
	fin.read( &trips[i].destinations[j][0], len );
	fin.read( (char*)&trips[i].destinationCost[j] , sizeof(trips[i].destinationCost[j]) );
	}
	
	
	fin.read( (char*)&trips[i].packingCount, sizeof(trips[i].packingCount) );
	trips[i].packingList = new string [trips[i].packingCount];
	trips[i].packed = new bool [trips[i].packingCount];
	
	for(int k = 0 ; k < trips[i].packingCount ; k++){
		fin.read( (char*)&len, sizeof(len) );
		trips[i].packingList[k].resize(len);
		fin.read( &trips[i].packingList[k][0] , len);
		fin.read( (char*)&trips[i].packed[k] , sizeof(trips[i].packed[k]) );
		}
	}
}

int main() {
    while (true) {
        cout << "\n=============== TRAVEL PLANNER MENU ===============\n";
        cout << "1. Add Trip\n";
        cout << "2. Remove Trip\n";
        cout << "3. Edit Trip\n";
        cout << "4. Display Trip\n";
        cout << "5. List All Trips\n";
        cout << "6. Search Trip by Name\n";
        cout << "7. Destination Menu\n";
        cout << "8. Packing Menu\n";
        cout << "9. Save to Text File\n";
        cout << "10. Load from Text File\n";
        cout << "11. Save to Binary File\n";
        cout << "12. Load from Binary File\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting...\n";
            break;
        }

        if (choice == 1) {
            addTrip();
        }

        else if (choice == 2) {
            int idx;
            cout << "Enter Trip Number: ";
            cin >> idx;
            removeTrip(idx - 1);
        }

        else if (choice == 3) {
            int idx;
            cout << "Enter Trip Number: ";
            cin >> idx;
            editTrip(idx - 1);
        }

        else if (choice == 4) {
            int idx;
            cout << "Enter Trip Number: ";
            cin >> idx;
            displayTrip(idx - 1);
        }

        else if (choice == 5) {
            listAllTrips();
        }

        else if (choice == 6) {
            searchTripByName();
        }

        else if (choice == 7) {
            displayDestinationsMenu();
        }

        else if (choice == 8) {
            packingMenu();
        }

        else if (choice == 9) {
            ofstream fout("Travel_Manager.txt");
            if (fout.is_open()) {
                saveToTextFile(fout);
                cout << "Saved Successfully.\n";
            }
            fout.close();
        }

        else if (choice == 10) {
            ifstream fin("Travel_Manager.txt");
            if (fin.is_open()) {
                loadFromTextFile(fin);
                cout << "Loaded Successfully.\n";
            }
            fin.close();
        }

        else if (choice == 11) {
            ofstream fout("Travel_Manager_Binary.bin", ios::binary);
            if (fout.is_open()) {
                saveToBinaryFile(fout);
                cout << "Saved Successfully.\n";
            }
            fout.close();
        }

        else if (choice == 12) {
            ifstream fin("Travel_Manager_Binary.bin", ios::binary);
            if (fin.is_open()) {
                loadFromBinaryFile(fin);
                cout << "Loaded Successfully.\n";
            }
            fin.close();
        }

        else {
            cout << "Invalid Input!\n";
        }
    }
    
    for(int i = 0; i < tripCount; i++) {
    delete[] trips[i].destinations;
    delete[] trips[i].destinationCost;
    delete[] trips[i].packingList;
    delete[] trips[i].packed;
	}
	delete[] trips;
	
	
    return 0;
}