#include <iostream>
#include <string>
#include <cmath>
using namespace std;
void AddProduct(string ProductName[],int& ProductNumber,int PurchasePrice[],int SellPrice[])
{
    cout << "Please enter the product name\n";
    getline(cin, ProductName[ProductNumber]);
    do
    {
        cout << "Please enter purchase price\n";
        cin >> PurchasePrice[ProductNumber];
        if(PurchasePrice[ProductNumber]<=0)
            cout << "Invalid price,Please try again\n";
    }
    while(PurchasePrice[ProductNumber]<=0);
    do
    {
        cout << "Please enter sell price\n";
        cin >> SellPrice[ProductNumber];
        if(SellPrice[ProductNumber]<=0)
            cout << "Invalid price,Please try again\n";
    }
    while(SellPrice[ProductNumber]<=0);
    ProductNumber++;
}
int ProductIndexSearch(string ProductName[],int ProductNumber)
{
    string Product_Name;
    getline(cin, Product_Name);
    for(int i=0; i<ProductNumber; i++)
    {
        if(ProductName[i]==Product_Name)
            return i;
    }
    return -1;
}
void PurchaseProduct(string ProductName[],int ProductNumber,int ProductQuantity[],int PurchasePrice[])
{
    if(ProductNumber==0)
    {
        cout << "There is no product added yet\n";
        return;
    }
    int ProductIndex;
    do
    {
        cout << "Please enter the name of the product you want to purchase\n";
        ProductIndex=ProductIndexSearch(ProductName,ProductNumber);
        if(ProductIndex<0)
        {
            cout << "There is no product with this name,Please try again\n";
        }
    }
    while(ProductIndex<0);
    int x;
    do
    {
        cout << "Please enter the amount purchased of the product\n";
        cin >> x;
        if(x<=0)
            cout << "Invalid amount,Please try again\n";
    }
    while(x<=0);
    ProductQuantity[ProductIndex]+=x;
    cout << "Purchase invoice :\n";
    cout << "Product purchased " << ProductName[ProductIndex]
         << "\n" << "Purchased amount " << x << "\n"
         << "Total invoice amount : " << x*PurchasePrice[ProductIndex] << "EGY\n"
         << "Available stock of product " << ProductQuantity[ProductIndex] << endl;
}
int SellProduct(string ProductName[],int ProductNumber,int ProductQuantity[],int PurchasePrice[],int SellPrice[])
{
    if(ProductNumber==0)
    {
        cout << "There is no product added yet\n";
        return 0;
    }
    int ProductIndex;
    do
    {
        cout << "Please enter the name of the product you want to sell\n";
        ProductIndex=ProductIndexSearch(ProductName,ProductNumber);
        if(ProductIndex<0)
        {
            cout << "There is no product with this name,Please try again\n";
        }
    }
    while(ProductIndex<0);
    if(ProductQuantity[ProductIndex]==0)
    {
        cout << "We have not purchase this product yet\n";
        return 0;
    }
    int x;
    do
    {
        cout << "Please enter the amount sold of the product\n";
        cin >> x;
        if(x<=0)
            cout << "Invalid amount,Please try again\n";
        else if(x>ProductQuantity[ProductIndex])
            cout << "We only have " << ProductQuantity[ProductIndex] << " in our stock,Please try again\n";
    }
    while((x<=0)||(x>ProductQuantity[ProductIndex]));
    ProductQuantity[ProductIndex]-=x;
    int SellProfit=x*(SellPrice[ProductIndex]-PurchasePrice[ProductIndex]);
    cout << "Sell bill :\n";
    cout << "Product sold " << ProductName[ProductIndex]
         << "\n" << "Sell price " << SellPrice[ProductIndex]
         << "\n" << "Sell amount " << x << "\n"
         << "Total invoice amount : " << x*SellPrice[ProductIndex] << "EGY\n";
    if(SellProfit>0)
        cout << "Sell profit " << SellProfit << endl;
    else if(SellProfit<0)
        cout << "Sell loss " << abs(SellProfit) << endl;
    else if (SellProfit==0)
        cout << "No profit of this sell\n";
    cout << "Available stock of product " << ProductQuantity[ProductIndex] << endl;
    if(ProductQuantity[ProductIndex]<10)
        cout << "Warning! there are less than 10 elements of " << ProductName[ProductIndex] << " available, Please replenish stock\n";
    return SellProfit;
}
void StockSummary(string ProductName[],int ProductNumber,int ProductQuantity[],int PurchasePrice[],int SellPrice[])
{
    if(ProductNumber==0)
    {
        cout << "There is no product added yet\n";
        return;
    }
    cout << "Summary of the stock\n";
    for(int i=0; i<ProductNumber; i++)
    {
        cout << "****************************\n";
        cout << "Product name " << ProductName[i]
             << "\nStock of the product " << ProductQuantity[i]
             << "\nPurchase Price for unit " << PurchasePrice[i] << "\t Sell price for unit " << SellPrice[i] << endl;
        cout << "****************************\n";
    }
}
void Applying(char UserChoice,string ProductName[],int& ProductNumber,int ProductQuantity[],int PurchasePrice[],int SellPrice[],int& TotalProfit)
{
    switch(UserChoice)
    {
    case '1':
        cin.ignore(1,'\n');
        AddProduct(ProductName,ProductNumber,PurchasePrice,SellPrice);
        cout << endl;
        break;
    case '2':
        cin.ignore(1,'\n');
        PurchaseProduct(ProductName,ProductNumber,ProductQuantity,PurchasePrice);
        cout << endl;
        break;
    case '3':
        cin.ignore(1,'\n');
        TotalProfit+=SellProduct(ProductName,ProductNumber,ProductQuantity,PurchasePrice,SellPrice);
        cout << endl;
        break;
    case '4':
        if(TotalProfit>0)
            cout << "Total profit " << TotalProfit << "EGY" << endl;
        else if(TotalProfit<0)
            cout << "Total loss " << abs(TotalProfit) << "EGY" << endl;
        else if (TotalProfit==0)
            cout << "No profit\n";
        cout << endl;
        break;
    case '5':
        StockSummary(ProductName,ProductNumber,ProductQuantity,PurchasePrice,SellPrice);
        cout << endl;
        break;
    default:
        cout << endl;
        break;
    }
}
int main()
{
    cout << "Welcome to our EPR mini system\n"  << endl;
    char UserChoice=' ';
    string ProductName[100];
    int ProductQuantity[100]= {0};
    int PurchasePrice[100]= {0};
    int SellPrice[100]= {0};
    int ProductNumber=0;
    int TotalProfit=0;
    while(UserChoice!='0')
    {
        cout << "Please choose what you want to do\n"
             << "Press 1 to add product\n"
             << "Press 2 to purchase product\n"
             << "Press 3 to sell product\n"
             << "Press 4 to show net profit or loss\n"
             << "Press 5 to show summary of the stock\n"
             << "Press 0 to end program\n";
        cin >> UserChoice;
        if(UserChoice!='1'&&UserChoice!='2'&&UserChoice!='3'&&UserChoice!='4'&&UserChoice!='5'&&UserChoice!='0')
            cout << "Invalid choice, Please try again\n";
        Applying(UserChoice,ProductName,ProductNumber,ProductQuantity,PurchasePrice,SellPrice,TotalProfit);
    }
}
