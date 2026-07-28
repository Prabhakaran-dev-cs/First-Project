#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//=================== Patient Structure =======================

typedef struct list {

    int id ;
    char name[50] ;
    int age ;
    char Problem[50] ;
    int Priority ;

    struct list* next ;
}List ;

//================== Priority Queue ============================

typedef struct Queue{

    List* patient ;
    struct Queue* next ;
}Queue ;

//================== Avl Tree =================================

typedef struct Tree{
    int id ;
    List* patient ;
    struct Tree* left ;
    struct Tree* right ;
    int height ;

}Tree ;

//=================== Stack Structure ==========================

typedef struct stack{
    List PatientData ;
    struct stack* next ;
}Stack ;

//==================== Globals =================================

List* head = NULL ;

Queue* front = NULL ;
Queue* rear = NULL ;

Stack* top = NULL ;

Tree* PrimaryRoot = NULL ;


//================ is Empty Queue ===========================

int isempty(){

    return front == NULL && rear == NULL ;
}

//================ reate Queue Datatype ===================

Queue* createQueueNode( List* patient ) {

    Queue* newNode = ( Queue* )malloc( sizeof( Queue ) ) ;

    if ( newNode == NULL ) { 

        printf("Memory Allocation Failed!\n") ;
        exit(EXIT_FAILURE);
    }

    newNode->patient = patient ;
    newNode->next = NULL ;

    return newNode ;
}

//================ Insert as Per Priority in Queue ============

void enqueuePriorityPatient(List* patient)
{
    Queue* newNode = createQueueNode(patient);

    if (front == NULL)
    {
        front = rear = newNode;
        return;
    }

    // Highest Priority (1)
    if (patient->Priority == 1)
    {
        // Insert at beginning if first node isn't priority 1
        if (front->patient->Priority != 1)
        {
            newNode->next = front;
            front = newNode;
            return;
        }

        // FIFO among Priority 1
        Queue* temp = front;

        while (temp->next != NULL &&
               temp->next->patient->Priority == 1)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;

        if (newNode->next == NULL)
            rear = newNode;

        return;
    }

    // Priority 2 goes at the end
    rear->next = newNode;
    rear = newNode;
}


//=============== Insert At The End ( List ) ==================


/*
void insertList( List* node ){

    if( head == NULL ){
        head = node ;
        enqueuePriorityPatient( node ) ;
        return ;
    }

    List* temp = head ;
    while( temp->next )
        temp = temp->next ;

    temp->next = node ;

    enqueuePriorityPatient( node ) ;
}

*/

void insertList( List* node ){

    if( head == NULL ){
        head = node ;
        enqueuePriorityPatient( node ) ;
        return ;
    }

    List* temp = head ;
    while( temp->next )
        temp = temp->next ;

    temp->next = node ;

    enqueuePriorityPatient( node ) ;
}

//================== Create List Node ======================

List* createList()
{
    List* patient = (List*)malloc(sizeof(List));

    if (patient == NULL) {
        printf("Memory Allocation Failed!\n");
        exit(EXIT_FAILURE);
    }

    patient->id = 0;
    patient->age = 0;
    patient->Priority = 2 ;

    patient->name[0] = '\0' ;
    patient->Problem[0] = '\0' ;

    patient->next = NULL ;

    return patient ;
}

//=============== Get the User Detials======================

List* getUserDetials()
{
    List* patient = createList();

    do
    {
        printf("Patient ID : ");
        scanf("%d", &patient->id);

        if (patient->id <= 0)
            printf("ID must be greater than 0.\n");

    } while (patient->id <= 0);

    printf("Enter Name : ");
    scanf(" %49[^\n]", patient->name);

    do
    {
        printf("Enter Age : ");
        scanf("%d", &patient->age);

        if (patient->age <= 0 || patient->age > 120)
            printf("Invalid Age! Enter between 1 and 120.\n");

    } while (patient->age <= 0 || patient->age > 120);

    printf("Enter Problem : ");
    scanf(" %49[^\n]", patient->Problem);

    do
    {
        printf("Priority (1 = Emergency, 2 = Normal): ");
        scanf("%d", &patient->Priority);

        if (patient->Priority != 1 && patient->Priority != 2)
            printf("Priority must be 1 or 2.\n");

    } while (patient->Priority != 1 && patient->Priority != 2);

    return patient;
}



//============== Insert in Avl Tree ========================

//Calculating The Height

int Height( Tree* root ){

    if( root == NULL )  return 0 ;
    return root->height ;
}

// Get Balance Factor

int BF( Tree* root ){

    if( root == NULL )  return 0 ;
    return Height( root->left )-Height( root->right ) ;
}

//Get the Max Value

int Max( int a , int b ){

    return  a>b ? a : b ;
}

//get right minimum value

int getRightMin( Tree* root )
{
    while( root->left )
        root = root->left ;
    return root->id ;
}

//creating the root 

Tree* createTreeChild( int id , List* nn  ){

    Tree* root = ( Tree* )malloc( sizeof( Tree ) ) ;
    root->id = id ;
    root->patient = nn ;
    root->left = NULL ;
    root->right = NULL ;
    root->height = 1 ;
    return root ;
}

//Right Rotation

Tree* RR( Tree* root ){

    Tree* next = root->left ;
    Tree* temp = next->right ;

    next->right = root ;
    root->left = temp ;

    root->height = 1 + Max( Height( root->left ) , Height( root->right ) ) ;
    next->height = 1 + Max( Height( next->left ) , Height( next->right ) ) ;

    return next ;
}

//Left Rotation

Tree* LL( Tree* root ){

    Tree* next = root->right ;
    Tree* temp = next->left ;

    next->left = root ;
    root->right = temp ;

    root->height = 1 + Max( Height( root->left ) , Height( root->right )) ;
    next->height = 1 + Max( Height( next->left ) , Height( next->right )) ;

    return next ;
}

//insertion in AVL Tree

Tree* insertTree( int id , List* nn , Tree* root  ){

    //Normal Bst Insertion
    if( root == NULL )  return createTreeChild( id , nn ) ;

    if( root->id < id )
        root->right = insertTree( id , nn , root->right ) ;

    else if( root->id > id )
        root->left = insertTree( id , nn , root->left ) ;

    else
        return root ;  //For Duplicates

    //Updata Height
    root->height = 1 + Max( Height( root->left ) , Height( root->right ) ) ;

    int balance = BF( root ) ;

    //4 cases

    //LL
    if( balance > 1 && id < root->left->id )
        return RR( root ) ;
    
    //RR
    if( balance < -1 && id > root->right->id )
        return  LL( root ) ;
  
    //LR
    if( balance > 1 && id > root->left->id ){

        root->left = LL( root->left ) ;
        return  RR( root ) ;
    }

    //RL
    if( balance < -1 && id < root->right->id ){
        
        root->right = RR( root->right ) ;
        return  LL( root ) ;
    }

    return root ;

}

//============== searching in Tree ==============================

Tree* searchBST( Tree* root , int id ) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchBST(root->left, id);

    return searchBST(root->right, id);
}


//============= Register Function ===========================


void registerPatient(){

    List* newPatient = getUserDetials() ;

    if( searchBST( PrimaryRoot , newPatient->id ) != NULL ){
        printf("Patient with ID %d already exists!\n", newPatient->id) ;
        free(newPatient) ; // Free the allocated memory for the new patient
        return ;
    }

    insertList( newPatient ) ;

    PrimaryRoot = insertTree( newPatient->id , newPatient , PrimaryRoot ) ;

    printf("Patient Registerd Sucessfully!\n") ;
}


//================= Search Function =============================

void searchPatient() {
    int id;

    printf("Enter Patient ID To Search: ");
    scanf("%d", &id);

    Tree* result = searchBST( PrimaryRoot , id ) ;

    if (result == NULL) {
        printf("Patient Not Found!\n");
        return;
    }

    List *p = result->patient ;

    printf("\nPatient Found:\n");
    printf("ID       : %d\n", p->id) ;
    printf("Name     : %s\n", p->name) ;
    printf("Age      : %d\n", p->age) ;
    printf("Disease  : %s\n", p->Problem) ;
}

//================= Delete from Tree ===========================

Tree* deleteFromTree( Tree* root , int id ){

    if( root == NULL )  return root ;

    if( id < root->id )
        root->left = deleteFromTree( root->left , id ) ;

    else if( id > root->id )
        root->right = deleteFromTree( root->right , id ) ;

    else{

        if( root->left == NULL || root->right == NULL ){

            Tree* temp = root->left ? root->left : root->right ;

            if( temp == NULL ){
                temp = root ;
                root = NULL ;
            }

            else
                *root = *temp ;

            free(temp) ;
        }

        else{

            int minValue = getRightMin( root->right ) ;
            List* patientData = searchBST( PrimaryRoot , minValue )->patient ;
            root->id = minValue ;
            root->patient = patientData ;
            root->right = deleteFromTree( root->right , minValue ) ;
        }
    }

    if( root == NULL )  return root ;

    //Update Height
    root->height = 1 + Max( Height( root->left ) , Height( root->right ) ) ;

    int balance = BF( root ) ;

    //4 cases

    //LL
    if( balance > 1 && BF(root->left) >= 0 )
        return RR( root ) ;
    
    //RR
    if( balance < -1 && BF(root->right) <= 0 )
        return LL( root ) ;
  
    //LR
    if( balance > 1 && BF(root->left) < 0 ){

        root->left = LL( root->left ) ;
        return RR( root ) ;
    }

    //RL
    if( balance < -1 && BF(root->right) > 0 ){
        
        root->right = RR( root->right ) ;
        return LL( root ) ;
    }

    return root ;
}

//================ Dequeue Patient ===========================

void deleteFromQueue(int id)
{
    if(front == NULL)
        return;

    Queue *temp = front;
    Queue *prev = NULL;

    while( temp != NULL && temp->patient->id != id ) {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
        return;

    if(prev == NULL){

        front = front->next;

        if(front == NULL)
            rear = NULL;
    }
    else {
        prev->next = temp->next;

        if(temp == rear)
            rear = prev;
    }

    free(temp);
}
//================ Delete from List =======================

int deleteFromList(int id) {

    if(head == NULL)
        return 0;

    List *temp = head;
    List *prev = NULL;

    while( temp != NULL && temp->id != id ){
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
        return 0 ;

    if(prev == NULL)
        head = head->next ;
    else
        prev->next = temp->next;

    free( temp ) ;

    return 1 ;
}

//================= Push to Stack ========================

void pushToStack(List *patientData) {

    Stack *newNode = (Stack*)malloc(sizeof(Stack)) ;

    if(newNode == NULL) {

        printf("Memory Allocation Failed!\n") ;
        exit(EXIT_FAILURE) ;
    }

    newNode->PatientData = *patientData ; 
    newNode->PatientData.next = NULL ;

    newNode->next = top  ;
    top = newNode ;
}

//================ Delete Patient =========================

void deletePatient()  {
    int id ;

    printf("Enter Patient ID To Delete : ") ;
    scanf("%d",&id) ;

    Tree *result = searchBST( PrimaryRoot,id ) ;

    if(result == NULL)
    {
        printf("Patient Not Found!\n");
        return;
    }

    pushToStack( result->patient ) ;

    deleteFromQueue( id ) ;

    PrimaryRoot = deleteFromTree(PrimaryRoot,id);

    deleteFromList( id ) ;

    printf("Patient Deleted Successfully!\n") ;
}

//================= Undo Delete =======================

void undoDelete()
{
    if(top == NULL)
    {
        printf("No Deleted Patients To Restore.\n");
        return;
    }

    if(searchBST(PrimaryRoot, top->PatientData.id) != NULL)
    {
        printf("Patient ID already exists.\n");

        Stack *temp = top;
        top = top->next;
        free(temp);

        return;
    }

    List *patient = createList();

    *patient = top->PatientData;
    patient->next = NULL;

    insertList(patient);

    PrimaryRoot = insertTree(patient->id, patient, PrimaryRoot);

    Stack *temp = top;
    top = top->next;
    free(temp);

    printf("Undo Successful! Patient Restored.\n");
}

// ================= DISPLAY PATIENTS =================

void displayPatients() {

    List* temp = head ;

    if ( temp == NULL ) {
        printf("\nNo Patients Found!\n");
        return;
    }

    printf("\n--- Patient Records ---\n");

    while (temp != NULL) {
        printf("\nID       : %d", temp->id) ;
        printf("\nName     : %s", temp->name) ;
        printf("\nAge      : %d", temp->age) ;
        printf("\nDisease  : %s\n", temp->Problem ) ;

        temp = temp->next;
    }
}

void displayAsPerPriority() {

    if( front == NULL ){
        printf("No Patients.\n") ;
        return ;
    }

    Queue* temp = front ;

    while( temp != NULL ) {

        List* temp2 = temp->patient ;
        
        printf("\nID       : %d", temp2->id) ;
        printf("\nName     : %s", temp2->name) ;
        printf("\nAge      : %d", temp2->age) ;
        printf("\nDisease  : %s\n", temp2->Problem ) ;

        temp = temp->next ;
    }
}

// ================= MAIN =================

int main() {
    int choice;
    

    while (1) {

        printf("\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n") ;

        printf("\n1. Register Patient") ;
        printf("\n2. Display Patients") ;
        printf("\n3. Display the Patients As per Priority ") ;
        printf("\n4. Search Patient") ;
        printf("\n5. Delete Patient ") ;
        printf("\n6. Undo Delete ") ;
        printf("\n7. Exit") ;

        printf("\n\nEnter Choice: ") ;
        scanf("%d", &choice) ;

        switch (choice) {
            case 1 :
                registerPatient() ;
                break ;

            case 2 :
                displayPatients() ;
                break ;

            case 3 :
                displayAsPerPriority() ;
                break ;

            case 4 :
                searchPatient() ;
                break ;

            case 5 :
                deletePatient() ;
                break ;

            case 6 :
                undoDelete() ;
                break ;

            case 7 :
                printf("Exiting Program...\n") ;
                exit(0) ;

            default:
                printf("Invalid Choice!\n") ;
        }
    }

    return 0 ;

}