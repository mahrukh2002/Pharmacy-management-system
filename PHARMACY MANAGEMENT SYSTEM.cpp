#include <iostream>
#include<stdlib.h>
#include<conio.h>
#include <string>
#include <cstdio>
#include <fstream>
#include <windows.h>
#include <iomanip>
#define max 10
using namespace std;
	ofstream out;
struct node 
{
	int receiptNo,num, num2;
	string Cus_Name;
	string date;
	string username;
   string password;
	int med_quantity[10];
//	string type = {"OTC"};
	int x, menu2[10];
    double med_amt[10];
    string Med_Name[10]={"Disprine","Panadol","Azamox","Brofin","Flagel","Cal Tablet",
	"Amino Zinc Tablet","Burnex","Fabuloss 5","Royal Propollen"};
	double Medicine[10] = {20.00,20.00,250.00,30.00,40.00,5.00,7.00,4.00,3.00,5.00};
	double tot_order;
	node *next;
	node* prev;
};		
node*head;
node *starting_point = NULL;
//to create the account

void account() 
{
			system("cls");
    ofstream savedaccount;
   node* temp = new node;
cout<<"\n\n\tPharmacy Management System Admin Home"<<endl;
jump:
   cout << "\nPlease enter a username : " ;
   cin >> temp->username;
        

    if( (!isalpha(temp->username[0])) )
    {
    	cout<<"Enter the username again "<<endl;
        goto jump;
    }
    else 
   cout << "Please enter a password :" ;
   cin >> temp->password;
   
   string fil = temp->username+"_login.txt";
	savedaccount.open(fil.c_str());
   savedaccount << temp->username << " " << temp->password << endl;
   savedaccount.close();
   cout << "Account created!" << endl;
   	system ("PAUSE");

    system("cls");
}
void order()		
{
	system("cls");
	int i;
    int options, med_quantity, med_price,None;
	cout <<"\nAdd Order Details\n";
	
	node *temp;
	temp=new node;

	struct node ne;

	cout<<"\t\t======================================================="<<endl;
	cout<<"\t\tMed ID"<<"\t\tMed NAME"<<"\t\tMed PRICE"<<endl;
	cout<<"\t\t======================================================="<<endl;
	for( int j=0;j<10;j++){
		cout<<"\t\t"<<j+1<<"\t\t   "<<ne.Med_Name[j]<<"\t\t"<<ne.Medicine[j]<<endl;
	}
    
	temp = new node;
	cout << "Type Order no: ";
    cin >> temp->receiptNo;
    jump:
	cout<< "Enter Customer Name: ";
	cin>> temp->Cus_Name;
	 if( (!isalpha(temp->Cus_Name[0])) )
    {
    	cout<<"Enter the customer name again "<<endl;
        goto jump;
    }
    else
	cout<<"Enter Date : ";
	cin>>temp->date;
	cout << "How many Medicine would you like to order:"<< endl;
	cout<<"( Maximum is 10 order for each transaction ) \n";
	cout << "  " ;
	cin >> temp->x;
	
out.open("medorder.txt",std::fstream::in | std::fstream::out | std::fstream::app);
out<<temp->receiptNo<<"\t\t"<<temp->Cus_Name<<"\t\t"<<temp->date <<"\t\t"<<temp->x;
out.close();
	if (temp->x >10)
	{
		cout << "The Medicine you order is exceed the maximum amount of order !";
		system("pause");
	}
	else{
	for (i=0; i<temp->x; i++)
	{
		
		cout << "Please enter your selection : "<<endl;
		cin>> temp->menu2[i];
        cout<< "Medicine Name: " <<temp->Med_Name[temp->menu2[i]-1]<<endl;
        cout << "How many medicine do you want: ";
        cin >> temp->med_quantity[i];
        temp->med_amt[i] = temp->med_quantity[i] * temp->Medicine[temp->menu2[i]-1];
        cout << "The amount You need to pay is: " << temp->med_amt[i]<<" Rs"<<endl;
        
        out.open("medorder.txt",std::fstream::in | std::fstream::out | std::fstream::app);
        out<<"\t\t"<<temp->Med_Name[temp->menu2[i]-1]<<"\t\t"<<temp->med_quantity[i]<<"\t\t"<<temp->med_amt[i] <<endl;
        out.close();
        system("PAUSE");
                      
	}


    cout << "Order Taken Successfully"<<endl;
    cout<<"##########################################################################"<<endl;
    cout << "Go to Reciept Menu to Pay The Bill"<<endl;
    cout<<"##########################################################################"<<endl;
	system ("PAUSE");

    temp->next=NULL;
	if(starting_point!=NULL)
	{
		temp->next=starting_point;
		starting_point->prev=temp;
	}
	starting_point=temp;
	system("cls");
}
}


void order_list()		
{
		system("cls");
	int i;	
	bool found;			
	node *temp;

	temp=starting_point;
	found = false;
	
	cout<<" Enter the Reciept Number To Print The Reciept\n";
	cin>>temp->num2;

	cout<<"\n";
	cout <<"\t\tHere is the Order list\n"; 
	if(temp == NULL) 
	{
		cout << "\tThere is no Order to show\n\t\t\tSo The List is Empty\n\n\n";
	}
	while(temp !=NULL && !found)
	{
		if (temp->receiptNo==temp->num2)
		{
			found = true;
		}
		else
		{
			temp = temp -> next;
		}
        if (found)	
        {
        	
    string fil = temp->Cus_Name+"_bill.txt";
	out.open(fil.c_str());
	out<<"\n\n";
	//file
	
		out << "\t###############################################################################" << endl;
		out << "\t|                    Pharmacy Management System Bill                          |" << endl;
		out << "\t###############################################################################" << endl;
	//print 
		cout <<"Reciept Number : "<<temp->receiptNo;
		cout <<"\n";
		cout<<"Customer Name: "<<temp->Cus_Name<<endl;		
		cout<<"Order Date : "<<temp->date<<endl;	
		
	//file
        out <<"\t| Reciept Number : "<<temp->receiptNo<<"                                                          |" <<endl;
		out << "\t###############################################################################" << endl;
        out <<"\t Customer Name: "<<temp->Cus_Name<<endl;
		out << "\t###############################################################################" << endl;		
		out <<"\t Order Date : "<<temp->date<<endl;
	//print 
		cout<<"##########################################################################"<<endl;		
		cout << "##########################################################################" << endl;
		cout << "|  Medicine Type |     Medicine Name    |  	Quantity     |    Total Price |" << endl;
		cout << "##########################################################################" << endl;
	//file 
		out << "\t###############################################################################" << endl;
		out << "\t|  Medicine Type |     Medicine Name    |  	Quantity     |    Total Price |" << endl;
		out << "\t###############################################################################" << endl;
		for (i=0;i<temp->x;i++)
		{
	//print 
			cout << temp->type <<"  \t\t";
			cout<<temp->Med_Name[temp->menu2[i]-1]<<"\t\t\t  ";
			cout<<temp->med_quantity[i] <<"\t\t";
			cout<< temp->med_amt[i]<<" Rs"<<endl;
			cout<<"##########################################################################"<<endl;
	//file 
	        out <<"\t|   "<<temp->type <<"  \t\t";
			out<<temp->Med_Name[temp->menu2[i]-1]<<"\t\t";
			out<<temp->med_quantity[i] <<"\t\t";
			out<<temp->med_amt[i]<<" Rs     "<<endl;
			out<<"\t###############################################################################"<<endl;
		}		
		temp->tot_order = temp->med_amt[0]+temp->med_amt[1]+temp->med_amt[2]+temp->med_amt[3]+temp->med_amt[4]+temp->med_amt[5]+temp->med_amt[6]+temp->med_amt[7]
						+temp->med_amt[8]+temp->med_amt[9];
	//print 
		cout<<"\tTotal Bill is : "<<temp->tot_order;
		cout<<"\n";
		jump:
		cout << "Type the exact amount You need to pay: ";
       	cin >> temp->num;
       	if(temp->num>temp->tot_order){
       		cout<<"\tYour Return amount is "<<temp->num-temp->tot_order;
       		out<<"\tYour Return amount is"<<temp->num-temp->tot_order;
		   }
		else if (temp->num<temp->tot_order){
			cout<<"\tYou have to pay "<<temp->tot_order;
			cout<<endl;
			goto jump;
			
		}
		cout <<"\n";
		cout <<"\n";
		cout<<"\tPayment Done\nThank You\n";
		cout <<"\n##########################################################################\n";
	//file 
	    out<<"\t|Total Bill is :  "<<temp->tot_order;
		out<<"\n";
		out << "\t###############################################################################" << endl;
		out<<"\t|                        Thank You for Visiting                               |\n";
		out << "\t###############################################################################" << endl;
		}
		
}
	system ("PAUSE");

	system("cls");

}	

void deletee(int n)   
{ 
      system("cls");

    ifstream fin("medorder.txt");    
  out.open("temp.txt", ios::out); 
  
  char ch; 
  int line = 1;            
  while(fin.get(ch)) 
  {      
    if(ch == '\n') 
      line++; 
     
    if(line != n)      
      out<<ch; 
  } 
  out.close();  
  fin.close();   
  remove("medorder.txt");        
  rename("temp.txt", "medorder.txt");
}	

//to display the all sells
void summ(){
	system("cls");
   	cout<<"\t\t///////////////////////////////////////////////////////////////////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////////Welcome To The /////////////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////Pharmacy Management System//////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////////////////////////////////////////////////////////"<<endl;
    cout<<"\t\t//////////////////////////////////////All Sales List///////////////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////////////////////////////////////////////////////////"<<endl;
    cout<<endl;

	cout<<"ID\t\t"<<"|Name\t\t"<<"|Date\t\t"<<"  |No.of Medi\t\t"<<" |Medi Name\t   "<<"|Quantity\t\t"<<"|Price\t\t"<<endl;

			ifstream file("medorder.txt");
            string str;
            while (getline(file, str)) {
            cout << str << "\n";
  }

  
}	
//to quit the program
void quit() 
{
	cout<<"\nYou choose to exit.\n"<<endl;
	exit(0);
}	


//for buttons movement highlight color
void color(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),color);
}
//for buttons selextions 
void gotoxy(int x, int y)
{
    COORD c;
    c.X=x;
    c.Y=y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),c);
}
//main menu 
void menu(){
	
		system("cls");

	int menu;

    
         
    for(int i=0;;)
    {
system("cls");
     
        cout<<"\t\t\t1. To Create Account  \t\t\n";
        
       
		cout<<"\t\t\t2. To Order Medicine \t\t\n";

        
		cout<<"\t\t\t3. To Delete Order \t\t\n";

        
		cout<<"\t\t\t4. To Pay Bill \t\n";
        
        
        
		cout<<"\t\t\t5. To View Orders   \t\t \n";
		
		
        
		cout<<"\t\t\t6. To Exit\t\t\t\t\t\n";
		cout<<"\t\t\t Enter the choice :";
		int counter;
		cin>>counter;
        

       
        	switch(counter){
        		case 1:
        			{
					
        			string admin;
        			cout<<"Enter the admin password :";
        			m:
					cin>>admin;
        			if(admin=="admin"){
        			account();
					}
					else {
						cout<<"Enter the password again ";
						goto m;
					}
        			break;
        		}
        		case 2:
        		    order();	
                 break;
                case 3:
	                summ();
	                int n ;
	                 summ();
                    cout<<"Enter the line number you want to delete: ";
                     cin>>n;
                     deletee(n);  
                     summ();
				system("PAUSE");
                break;
                
                case 4:
	                order_list();	
                break;
                case 5:
                	{
					summ();
				system ("PAUSE");

                	break;
                }
                case 6:
	                quit();	
				goto a;
                break;
              
			}
            
        
       
        
        

        
		
    }
	a:
	cout<<"Thank you"<<endl;
	system ("PAUSE");
}
int main()	
{
	
	
	system("COLOR 09");
    cout<<"\n\n\n\n\n\n\n\n\n\t\t///////////////////////////////////////////////////////////////////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////////Welcome To The /////////////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////Pharmacy Management System//////////////////////////"<<endl;
    cout<<"\t\t///////////////////////////////////////////////////////////////////////////////////////"<<endl;
    

    cout<<"\n\n\n\t\t Press Any Key To Enter Login Screen"<<endl;
	

	while(getche() != '\r');
	system("cls");
	system("COLOR 07");
	string iuser;
	string ipass;
	for(int i = 0 ; i<3 ; i++)
	{
		ifstream savedaccount;
   
			system("cls");
	cout << "\n\n\n\n\t\t\t      ====== Pharmacy Management System ======";

    cout << "\n\t\t\t  Enter the username : " ;
    getline(cin,iuser);
    cout << "\n\t\t\t  Enter the password : ";
	getline(cin,ipass);
    string fil = iuser+"_login.txt";
	savedaccount.open(fil.c_str());
    string username2, password2;
   savedaccount >> username2 >> password2;
   savedaccount.close();
   if (iuser != username2 || ipass != password2)
    cout << "\n\t\t\t Incorrect login! Create new account or try again!" << endl;
        while(getche() != '\r');

    while(iuser == username2 && ipass == password2) 
    {
        menu();
	}
}
	return 0;
}

