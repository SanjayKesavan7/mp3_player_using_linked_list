#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define size 50
struct node{
	int id;
    char filePath[260];
	char title[50];
	char artist[50];
	int duration;
	struct node *next;
	struct node *prev;	

};


struct node *front = NULL;
struct node *rear = NULL;
struct node *current = NULL;
void addsong(){
	int id;
	char title[50];
	char artist[50];
	int duration;
    char filePath[260];
	
	printf("\nEnter the song id:");
	scanf("%d",&id);
	
    while ((getchar()) != '\n');
	printf("\nEnter the title:");
	scanf("%[^\n]",title);

    while ((getchar()) != '\n');
    printf("\nEnter the file path:");
    scanf("%[^\n]",filePath);
    while ((getchar()) != '\n');
	
	printf("\nEnter the artist name:");
	scanf("%[^\n]",artist);
    while ((getchar()) != '\n');

	printf("\nEnter the duration of the song:");
	scanf("%d",&duration);
	
	struct node *newnode = malloc(sizeof(struct node));
	strcpy(newnode->title,title);
	newnode->id=id;
	strcpy(newnode->artist,artist);
    strcpy(newnode->filePath, filePath);
	newnode->duration=duration;
	
	newnode->next=newnode;
	newnode->prev=NULL;
	if(front == NULL){
		front = newnode;
		rear = newnode;
		printf("\nSong added successfully!!");
		return;
	}
	
	rear->next=newnode;
	newnode->prev=rear;
	newnode->next=front;
	rear = newnode;
    front->prev = rear; // Make the list circular
	printf("\nSong added successfully!!");
	return;
	
}

void removesong(int n){

	//performs linked list deletion and performs the removal of song
	if(front == NULL){
	
		printf("No songs added so far!!");
		return;
	
	}
	struct node *cur = front->next;
	if(front->id == n){
		if(front == rear){
			struct node *temp = front;
			front = NULL;
			rear = NULL;
			free(temp);
			return;
		}
		struct node *temp = front;
		front->next->prev = rear;
		front = front->next;
		rear->next=front;
		free(temp);
		printf("\nSong removed successfully!!");
		return;
	}
	if(rear->id==n){
		struct node *temp = rear;
		rear=rear->prev;
		rear->next=front;
        front->prev=rear;
		
		free(temp);
		printf("\nSong removed successfully!!");
		return;
		
	}
	while((cur->id!=n)&&(cur!=front)){
		cur = cur->next;
	}
	
	
	if(cur==front){
		printf("\nThe given song id doesn't exist!!");
		return;
	}
	cur->prev->next=cur->next;
	cur->next->prev=cur->prev;
	free(cur);
	printf("\nSong removed successfully!!");
	return;

}
void display(){
	if(front == NULL){
		printf("\nNo Songs added so far!!");
		return;
	}
	struct node *cur=front;
	do{
		printf("\nThe song id: %d",cur->id);
		printf("\nThe title of the song: %s",cur->title);
		printf("\nThe artist of the song: %s",cur->artist);
		printf("\nThe duration of the song is: %d seconds",cur->duration);
		cur=cur->next;
	}while(cur!=front);



}
void playnext(){

    if (current == NULL) {
        printf("\nNo song is currently playing.");
        return;
    }
	current = current->next;
    char command[300];
    FILE *fp = fopen(current->filePath, "r");
    if(!fp){
        printf("\nThe given file path doesn't exist!!");
        return;
    }
    fclose(fp);
    sprintf(command,"start \"\" \"%s\"", current->filePath);

	
	printf("Playing your requested song...");
	printf("\nThe song id: %d",current->id);
	printf("\nThe title of the song: %s",current->title);
	printf("\nThe artist of the song: %s",current->artist);
	printf("\nThe duration of the song is: %d seconds",current->duration);
    system(command);
    return;
	
}
void playprev(){

	//checks the linked list and plays the previous song
    if (current == NULL) {
        printf("\nNo song is currently playing.");
        return;
    }
   
	current = current->prev;
    char command[300];
    FILE *fp = fopen(current->filePath, "r");
    if(!fp){
        printf("\nThe given file path doesn't exist!!");
        return;
    }
    fclose(fp);
    sprintf(command,"start \"\" \"%s\"", current->filePath);

	
	printf("\nPlaying the song....");
	printf("\nThe song id: %d",current->id);
	printf("\nThe title of the song: %s",current->title);
	printf("\nThe artist of the song: %s",current->artist);
	printf("\nThe duration of the song is: %d seconds",current->duration);
	system(command);
    return;

}
void playsong(){
    
	//plays the song
    char command[300];
    current = front;
    FILE *fp = fopen(current->filePath, "r");
    if(!fp){
        printf("\nThe given file path doesn't exist!!");
        return;
    }
    fclose(fp);
    sprintf(command,"start \"\" \"%s\"", current->filePath);
	printf("\nPlaying the song....");
	printf("\nThe song id: %d",current->id);
	printf("\nThe title of the song: %s",current->title);
	printf("\nThe artist of the song: %s",current->artist);
	// team mate's change
	printf("\nThe duration of the song is:%d minutes :%d seconds",current->duration/60,current->duration%60);
    system(command);
	
}

int main(){

    int n,choice;
	printf("\n Menu:\n1.Add a song\n2.Remove a song by number\n3.Display the playlist\n4.Play song\n5.Play next song\n6.Play previous song\n7.Exit");
	printf("\nEnter your choice:");
	scanf("%d",&choice);
	
	
	while(choice!=7){
		switch(choice){
			case 1:
				addsong();
				break;
				
			case 2:
				
				printf("\nEnter the song id:");
				scanf("%d",&n);
				removesong(n);
				break;
			case 3:
				display();
				
				break;
			case 4:
				playsong();
				break;
			case 5:
				playnext();
				break;
			case 6:
				playprev();
				break;
			case 7:
				break;
			default:
				printf("\nInvalid choice!!\n");
				break;
		}	
		printf("\nEnter your choice:");
		scanf("%d",&choice);
	}
    struct node *temp = front;
    while (temp != NULL) {
        struct node *next = temp->next;
        free(temp);
        temp = next;
        if (temp == front) break; // To avoid infinite loop in case of circular linked list
    }
    
	printf("\nExiting the program......\n");
	return 0; 

}
//first commit for DevOps

