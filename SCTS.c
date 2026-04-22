#include<stdio.h>
#include<conio.h>
#define MAX 20

int north[MAX] , west[MAX] , east[MAX], south[MAX];
int fn=-1, rn =-1;
int fs=-1, rs = -1;
int fw=-1, rw=-1;
int fe=-1, re =-1;

//----------sensors-------
int amb_n=0 , amb_s=0 , amb_w=0 , amb_e=0;
int vip_n=0, vip_s=0 , vip_w=0 , vip_e = 0;
int army_n =0, army_s =0 , army_w=0 , army_e=0;
int fire_fght_n = 0 , fire_fght_s = 0 , fire_fght_e = 0 , fire_fght_w = 0 ;

void enqueue(int a[] ,int *f ,int *r , int id){
    if(*r == MAX-1){
        printf("\nRoad full");
        return ;
    }
    if(*f == -1)
     *f = 0;
    a[++(*r)] = id;
}
int dequeue(int a[] , int *f , int *r ){
    if(*f == -1 || *f > *r)
       return -1;
    return a[(*f)++];

}
int count(int f , int r){
    if(f == -1 || f>r)
       return 0;
    return r - f + 1 ;
}
void  display_road(int a[] , int f , int r){
    if(f == -1 || f>r){
        printf("Empty Road ");
        return ;
    }
    for(int i=f ; i<=r ; i++){
        printf("%d " , a[i]);
    }
}

/// ----- VEHICLE TIMING-----

int getGreenTime(int vehicles){
    return 13 + vehicles * 2;
}
int getStopTime(int t){
    return t - 2;
}

//---------VEHICLES PRIORITY----------------//

void controlSignal(){
    
    if(amb_n){
        printf("\n Ambulance detected on NORTH → GREEN\n");
        dequeue(north,&fn,&rn);
        amb_n=0;
        return;
    }
    if(amb_s){
        printf("\n Ambulance detected on SOUTH → GREEN\n");
        dequeue(south,&fs,&rs);
        amb_s=0;
        return;
    }
    if(amb_e){
        printf("\n Ambulance detected on EAST → GREEN\n");
        dequeue(east,&fe,&re);
        amb_e=0;
        return;
    }
    if(amb_w){
        printf("\n Ambulance detected on WEST → GREEN\n");
        dequeue(west,&fw,&rw);
        amb_w=0;
        return;
    }
    if(vip_n){
        printf("\n VIP convey detected on NORTH → GREEN\n");
        dequeue(north,&fn,&rn);
        vip_n=0;
        return;
    }
    if(vip_s){
        printf("\n VIP convey detected on SOUTH → GREEN\n");
        dequeue(south,&fs,&rs);
        vip_s=0;
        return;
    }
    if(vip_e){
        printf("\n VIP convey detected on EAST → GREEN\n");
        dequeue(east,&fe,&re);
        vip_e=0;
        return;
    }
    if(vip_w){
        printf("\n VIP convey  detected on WEST → GREEN\n");
        dequeue(west,&fw,&rw);
        vip_w=0;
        return;
    }
    if(army_n){
        printf("\n Army vehicles  detected on NORTH → GREEN\n");
        dequeue(north,&fn,&rn);
        army_n=0;
        return;
    }
    if(army_s){
        printf("\n Army vehicles  detected on SOUTH → GREEN\n");
        dequeue(south,&fs,&rs);
        army_s=0;
        return;
    }
    if(army_e){
        printf("\n Army vehicles  detected on EAST → GREEN\n");
        dequeue(east,&fe,&re);
        army_e=0;
        return;
    }
    if(army_w){
        printf("\n Army vehicles  detected on WEST → GREEN\n");
        dequeue(west,&fw,&rw);
        army_w=0;
        return;
    }
    if(fire_fght_n){
        printf("\n fire_fght vehicles  detected on NORTH → GREEN\n");
        dequeue(north , &fn,&rn);
        fire_fght_n =0;
        return;
    }
    if(fire_fght_s){
        printf("\n fire_fght vehicles  detected on SOUTH → GREEN\n");
        dequeue(south, &fs,&rs);
        fire_fght_s =0;
        return;
    }
    if(fire_fght_e){
        printf("\n fire_fght vehicles  detected on EAST→ GREEN\n");
        dequeue(east , &fe,&re);
        fire_fght_e =0;
        return;
    }
     if(fire_fght_w){
        printf("\n fire_fght vehicles  detected on WEST→ GREEN\n");
        dequeue(west , &fw,&rw);
        fire_fght_w =0;
        return;
    }

    int n = count(fn , rn);
    int s = count(fs , rs);
    int e = count(fe , re);
    int w = count(fw , rw);

    int tn = getGreenTime(n);
    int ts = getGreenTime(s);
    int te = getGreenTime(e);
    int tw = getGreenTime(w);  

    //North

    if(n>=s && n>=e && n>=w && n>=0){
        int stop = getStopTime(tn);
        printf("\n>>> GREEN NORTH (%d vehicle pass)" , n);
        printf("\nSTOP TIME (other) : %d\n" , stop);

        for(int i=0 ; i<=n ; i++){
            int v = dequeue(north , &fn ,&rn);

            if(v!= -1){
                printf("Vehicle %d passed\n" , v);
                   
            }
           
        }

    }
   //South
    else if (s>=n && s>=e && s>=w && s>=0){
        int stop = getStopTime(ts);
        printf("\n>>> GREEN SOUTH(%d vehicle pass)" , s );
        printf("\n STOP TIME (other) : %d\n" , stop);

        for(int i=0 ; i<=s ; i++){
            int v = dequeue(south , &fs , &rs);

            if(v!= -1){
                printf("Vehicle %d passed\n" , v);
            }
           


        }

    }     
   // EAST
    else if (e>=n && e>=s && e>=w && e>=0){
        int stop = getStopTime(te);
        printf("\n>>> GREEN EAST (%d vehicle pass)" , e);
        printf("\n STOP TIME (other) : %d\n" , stop);

        for(int i=0 ; i<=e ; i++){
            int v = dequeue(east ,&fe , &re);

            if (v!=-1){
                printf("Vehicle %d passed\n" , v);
            }
             

        }
    }

    //WEST
    else if(w>=n && w>=s && w>=e && w>=0){
        int stop = getStopTime(tw);
        printf("\n>>> GREEN WEST (%d vehicle pass)" , w);
        printf("\n STOP TIME (other) : %d\n" , stop);

        for(int i=0 ; i<=w ; i++){
            int v = dequeue(west, &fw , &rw);

            if (v!=-1){
                printf("Vehicle %d passed\n" , v);
            }
          

        }
    }
    
    else{
        printf("NO VEHICLE ON ANY ROAD");
    }
       
}
int main(){
    int ch , road , id , type ;

    do{
        
        printf("\n------ SMART TRAFFIC SYSTEM-----\n");
        printf("\n1. Add Vehicles");
        printf("\n2. Control signal");
        printf("\n3. Display road ");
        printf("\n4. Activate sensors/camera");
        printf("\n5. Exit ");
        printf("\n Enter choice : ");
        scanf("%d",&ch);
 
        switch(ch){

            case 1:
                printf("\n Select road (1-N 2-S 3-E 4-W) : ");
                scanf("%d" ,&road);
                printf("Enter the ID : ");
                scanf("%d" , &id);
             

                if(road == 1) 
                    enqueue(north , &fn , &rn , id);
                else if(road == 2)
                    enqueue(south, &fs , &rs , id);
                else if(road == 3 )
                    enqueue(east , &fe , &re , id);
                else if(road == 4)
                    enqueue(west , &fw , &rw , id);
                break;
            
            case 2:
                controlSignal();
                break;
             
            case 3:
               printf("\n North : ") ;
               display_road(north,fn ,rn);

               printf("\n South : ");
               display_road(south ,fs , rs);

               printf("\n East : ");
               display_road(east , fe, re);

               printf("\n West : ");
               display_road(west , fw ,rw);
               
               printf("\n");
               break;

            case 4:
               
                printf("\n Select road (1-N 2-S 3-E 4-W) : ");
                scanf("%d" , &road);

                printf("1.Ambulance 2.VIP 3.Army 4.Fire_fighter : ");
                scanf("%d" , &type);


                if(road == 1 && type == 1)
                    amb_n = 1;
                else if(road == 2 && type == 1)
                    amb_s = 1;    
                else if(road == 3 && type ==1 )
                    amb_e = 1;
                else if (road == 4 && type ==1)
                    amb_w = 1 ;

                else if(road == 1 && type == 2)
                    vip_n = 1;
                else if(road == 2 && type == 2)
                    vip_s = 1;    
                else if(road == 3 && type == 2 )
                    vip_e = 1;
                else if (road == 4 && type ==2)
                    vip_w = 1 ;
                
                else if(road == 1 && type == 3)
                    army_n = 1;
                else if(road == 2 && type == 3)
                    army_s = 1;    
                else if(road == 3 && type == 3 )
                    army_e = 1;
                else if (road == 4 && type == 3)
                    army_w = 1 ;
                
                else if(road == 1 && type == 4)
                    fire_fght_n = 1;
                else if(road == 2 && type == 4)
                    fire_fght_s = 1;    
                else if(road == 3 && type ==4 )
                    fire_fght_e = 1;
                else if (road == 4 && type ==4)
                    fire_fght_w = 1 ;    
    
            printf("SENSOR ACTIVATED !");
            break;
        
        }

          
    }
    while(ch != 5);
     return 0;
}