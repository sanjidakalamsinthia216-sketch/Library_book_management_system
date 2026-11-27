#include<stdio.h>
#include<string.h>
#define MAX 100

struct Library{
    char author[50];
    char title[100];
    int id;
    float price;
    int status;

};

struct Library book[MAX];

int find_book(int count, int id){
    for(int i=0; i<count; i++){
        if(book[i].id==id){
            return i;
        }
    }
    return -1;
}

void print_book(struct Library *book){
    char *status;
    if(book->status==1){
        status = "Available";
    }
    else{
        status = "Unavailable";
    }
    printf("%-10d %-40s %-30s %-10.2f %-10s\n", book->id, book->title, book->author, book->price, status);
}

int add_book(int count){
    struct Library new_book;
    if(count>=MAX){
        printf("Library is full.\n");
        return count;
    }
    printf("Enter Book ID : ");
    scanf("%d", &new_book.id);
    if(new_book.id<=0){
        printf("Invalid Book ID.\n");
        return count;

    }
    if(find_book(count, new_book.id)!=-1){
        printf("Book with ID %d already exists.\n", new_book.id);
        return count;
    }
    printf("Enter Book Title : ");
    scanf(" %[^\n]s", new_book.title);
    printf("Enter Book Author : ");
    scanf(" %[^\n]s", new_book.author);
    do{
        printf("Enter Book Price : ");
        scanf("%f", &new_book.price);
        if(new_book.price<=0){
            printf("Invalid Book Price.\n");
        }
    }while(new_book.price<=0);

    do{
        printf("Enter Book Status (1 = Available, 0 = Unavailable) : ");
        scanf("%d", &new_book.status);
        }while(new_book.status!=0 && new_book.status!=1);
    book[count] = new_book;
    return count + 1;
}

void update_book(int count){
    int id, index, choice, status;
    printf("Enter Book ID to update : ");
    scanf("%d", &id);
    index = find_book(count, id);
    if(index==-1){
        printf("\nBook with ID %d not found.\n", id);
        return;
    }
    printf("1. Update price\n");
    printf("2. Update status\n");
    printf("Enter choice : ");
    scanf("%d", &choice);
    switch(choice){
        case 1:
            printf("Enter new price : ");
            scanf("%f", &book[index].price);
            if(book[index].price<=0){
                printf("\nInvalid Book Price.\n");
                return;
            }
            printf("\nBook price updated successfully.\n");
            break;
        case 2:
            printf("Enter book status (1 = Available, 0 = Unavailable) : ");
            scanf("%d", &status);
            if(status!=0 && status!=1){
                printf("\nInvalid status.\n");
                return;
            }
            book[index].status = status;
            printf("Book status updated successfully.\n");
            break;
        default:
            printf("\nInvalid choice.\n");
    }
}
    
 int remove_book(int count){
    int id, index;
    printf("Enter Book ID to delete : ");
    scanf("%d", &id);
    index = find_book(count, id);
    if(index==-1){
        printf("\nBook with ID %d not found.\n", id);
        return count;
    }
    for(int i=index; i<count-1; i++){
        book[i] = book[i+1];
    }
    printf("\nBook with ID %d deleted successfully.\n", id);
    return count - 1;   
}

void search_book(int count){
    int id, index;
    printf("Enter Book ID : ");
    scanf("%d", &id);
    index = find_book(count, id);
    if(index==-1){
        printf("\nBook with ID %d not found.\n", id);
        return;
    }
    printf("%-10s %-40s %-30s %-10s %-10s\n", "ID", "Title", "Author", "Price", "Status");
    print_book(&book[index]);
}

void display_books(int count){
    if(count==0){
        printf("\nNo books in the library.\n");
        return;
    }
    printf("%-10s %-40s %-30s %-10s %-10s\n", "ID", "Title", "Author", "Price", "Status");
    for(int i=0; i<count; i++){
       print_book(&book[i]);
    
}

}



int main(){


    int choice;
    int count = 0;

    strcpy(book[0].title, "Let Us C");
    strcpy(book[0].author, "Yashwant Kanetkar");
    book[0].id = 1101;
    book[0].price = 798;
    book[0].status = 0;
    strcpy(book[1].title, "Programming in C (3rd Edition)");
    strcpy(book[1].author, "Stephen G. Kochan");
    book[1].id = 1201;
    book[1].price = 1820;
    book[1].status = 1;
    strcpy(book[2].title, "C Programming (1st Edition)");
    strcpy(book[2].author, "K. N. King");
    book[2].id = 1202;
    book[2].price = 650;
    book[2].status = 1;

    count = 3;

    while(1){
    printf("\n\n\t\t Library Book Management System \t\t\n\n");
    printf("1. Add Book\n");
    printf("2. Update Book Details\n");
    printf("3. Delete Book\n");
    printf("4. Search Book\n");
    printf("5. Display All Books\n");
    printf("\nEnter choice : ");
    scanf("%d", &choice);
    printf("\n");

    if(choice<1 || choice>5){
        printf("\nInvalid choice. Exiting...\n");
        return 0;
    }

    switch (choice){
        case 1:
           count = add_book(count);
            break;
        case 2:
            update_book(count);
            break;
        case 3:
            count = remove_book(count);
            break;
        case 4:
            search_book(count);
            break;
        case 5:
            display_books(count);
            break;
        default:
            printf("\nInvalid choice. \n");
    }

}
return 0;
}
