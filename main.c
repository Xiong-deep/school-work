#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<termios.h>
#define MAX 1000

char my_getch( )
{
struct termios old , new;
tcgetattr (STDIN_FILENO, &old) ;
new = old;

new. c_lflag &= ~ (ICANON | ECHO) ; 
tcsetattr (STDIN_FILENO, TCSANOW,&new) ;

char c = getchar ();
tcsetattr (STDIN_FILENO, TCSANOW,&old) ;
return c;
}

struct studentmessage
{
   char ID[20];
   char name[20];
   char gender[10];
   double score[6];
};

struct student
{
    int count ;
    struct studentmessage stu[MAX];
};


struct student s;

void showmenu ()//主菜单
{
    char username [20];
    char password [20];
    strcpy(username,"2026");
    strcpy(password,"xgb1009");
    char username1 [20];
    char password1 [20];
    
    char ch;

    printf("****学生成绩管理系统登陆页面****\n");
    while(1)
    {
    printf("请输入4位账号:\n");
    scanf("%s",username1);

    while(getchar()!= '\n');
    printf("请输入密码,按回车结束:\n");

    int i = 0;
    while (1)
    {
       ch = my_getch() ;
       
       if(ch == '\n' ) break;

       if(i>8)
       {
        continue;
       }
       password1 [i++] = ch;
       printf ("*");
    }
     password1 [i] = '\0';
     printf ("\n");
    
   
    if(strcmp(username,username1)==0&&strcmp(password,password1)==0)
    {
        printf("登陆成功\n");
        break;
    }
    else
    {
      printf("密码或账号错误,请重新输入\n");
    }
    }    
}

void choice()
{
    printf("-----请选择要执行的操作----\n");
    printf("1----添加学生的信息和成绩\n");
    printf("2----查找学生的信息和成绩\n");
    printf("3----修改学生的信息和成绩\n");
    printf("4----显示全部学生的成绩以及各科平均分和总平均分\n");
    printf("5----显示在每个科目90分以上的人,以及不及格的人\n");
    printf("6----保存学生的成绩\n");
    printf("7____删除学生信息与成绩\n");
    printf("0----退出系统\n");
}

void addstudent()//添加学生信息和成绩
{
    if(s.count >= MAX)
    {
        printf("班级人数超过最大限制");
    }
    else{
    printf("请输入学生名字\n");
    char name[20];
    scanf("%s",name);
    strcpy(s.stu[s.count].name,name);

    printf("请输入学生学号\n");
    while(1)
    {
    char ID[20] = {0};
    scanf("%s",ID);
    int repeat = 0;
      for(int i = 0 ; i<s.count ; i++)
      {
        if(strcmp(s.stu[i].ID,ID) == 0)
        {
            repeat = 1;
            break;
        }
      }

      if(repeat == 1)
      {
        printf("学号重复，请重新输入\n");
      }
      else
      {
         strcpy(s.stu[s.count].ID,ID);
         break;
      }


    }
   

    while(1)
    {
    printf("请输入性别\n");
    printf("1----男\n");
    printf("2----女\n");
    char x[10];
    scanf("%s",x);

    if(strcmp(x,"1")==0||strcmp(x,"2")==0)
    {
        if(strcmp(x,"1")==0)
       {
        strcpy(s.stu[s.count].gender,"男");
       }
       else
       {
        strcpy(s.stu[s.count].gender,"女");
       }
       break;
    }
    printf("输入错误请重新输入\n");
    }

    printf("请输入学生的成绩\n");
    printf("学生的语文成绩\n");
    double chinese;
    scanf("%lf",&chinese);
    s.stu[s.count].score[1]=chinese;

    
    printf("学生的数学成绩\n");
    double math;
    scanf("%lf",&math);
    s.stu[s.count].score[2]=math;

    
    printf("学生的英语成绩\n");
    double English;
    scanf("%lf",&English);
    s.stu[s.count].score[3]=English;

   
    printf("学生的物理成绩\n");
    double physic;
    scanf("%lf",&physic);
    s.stu[s.count].score[4]=physic;

    printf("学生的化学成绩\n");
    double chemisty;
    scanf("%lf",&chemisty);
    s.stu[s.count].score[5]=chemisty;

    printf(" --添加成功-- \n");
    printf("按任意键继续\n");
    while(getchar()!= '\n');
    getchar();
    system("clear\n");

    s.count++;
    }
}

int lookstudent()//查找学生找到返回下标，找不到返回-1
{
    int x ;
    while(1)
    {
    printf("请输入查找方式\n");
    printf("1----姓名\n");
    printf("2----学号\n");

    scanf("%d" , &x);

    if(x==1||x==2)
    break;
    printf("输入错误重新输入\n");
    }

    if(x==1)
    {
    printf("请输入学生的名字\n");
    char name[20];
    scanf("%s",name);
    
    for(int i = 0 ; i<s.count ; i++)
    {
        if(strcmp(name,s.stu[i].name)==0)
        {
            return i;
        }
    }
    } 

    if(x==2)
    {
     printf("请输入学生的学号\n");
    char Id[20];
    scanf("%s",Id);

    for(int i = 0 ; i<s.count ;i++)
    {
        if(strcmp(Id,s.stu[i].ID)==0)
        {
            return i ;
        }
    }
        
    }
    
    return -1 ;

}

void lookstudentmessage()//查找学生的成绩
{
    int x = lookstudent();
    if(x==-1)
    {
        printf("查无此人\n");
    }
    else
    {
     printf("姓名：%s ",s.stu[x].name);
     printf("学号：%s ",s.stu[x].ID);
     printf("性别：%s ",s.stu[x].gender);
     printf("语文成绩：%.2f ",s.stu[x].score[1]);
     printf("数学成绩：%.2f ",s.stu[x].score[2]);
     printf("英语成绩：%.2f ",s.stu[x].score[3]);
     printf("物理成绩：%.2f ",s.stu[x].score[4]);
     printf("化学成绩：%.2f \n",s.stu[x].score[5]);
    }
    printf("按任意键继续\n");
    while(getchar()!= '\n');
    getchar();
    system("clear\n");

}

void revisestudentmessage()//修改学生成绩


{
    int oppo = lookstudent();
    if(oppo==-1)
    {
        printf("没有找到学生\n");
    }

    else
    {
        while(1){
       printf("请输入修改的选择\n");
       printf("1-----名字\n");
       printf("2-----学号\n");
       printf("3-----性别\n");
       printf("4-----语文成绩\n");
       printf("5-----数学成绩\n");
       printf("6-----英语成绩\n");
       printf("7-----物理成绩\n");
       printf("8-----化学成绩\n");
       printf("9-----退出修改\n");
       
       int x ;
       scanf("%d" , &x);

       if(x==1)
       {printf("请输入修改的名字\n");
       char name[20];
       scanf("%s",name);
       strcpy(s.stu[x].name,name);}

       if(x==2)
       {
       printf("请输入修改的ID\n");
       char ID[20];
       scanf("%s",ID);
       strcpy(s.stu[x].ID,ID);}

       if(x==3)
       {
       printf("请输入修改的性别\n");
       while(1)
    {
    printf("1----男\n");
    printf("2----女\n");
    char Gender[5];
    scanf("%s",Gender);

    if(strcmp(Gender,"1")==0||strcmp(Gender,"2")==0)
    {
        if(strcmp(Gender,"1")==0)
       {
        strcpy(s.stu[x].gender,"男");
       }
       else
       {
        strcpy(s.stu[x].gender,"女");
       }
       break;
    }
    printf("输入错误请重新输入\n");
    }
      }
       
      if(x==4)
      {
       printf("请输入修改的语文成绩\n");
       double chinese;
       scanf("%lf",&chinese);
       s.stu[x].score[1]=chinese;}

       if(x==5)
       {
       printf("请输入修改的数学成绩\n");
       double math;
       scanf("%lf",&math);
       s.stu[x].score[2]=math;}

       if(x==6)
       {
       printf("请输入修改的英语成绩\n");
       double English;
       scanf("%lf",&English);
       s.stu[x].score[3]=English;}

       if(x==7)
       {
       printf("请输入修改的物理成绩\n");
       double physic;
       scanf("%lf",&physic);
       s.stu[x].score[4]=physic;}

        if(x==8)
        {
       printf("请输入修改的化学成绩\n");
       double chemistry;
       scanf("%lf",&chemistry);
       s.stu[x].score[5]=chemistry;}

       if(x==9)
       {
        printf("欢迎下次修改\n");

        printf("按任意键继续\n");
     while(getchar()!= '\n');
     getchar();
     system("clear\n");
     return;
       }
     printf("修改成功\n");
     printf("按任意键继续\n");
     while(getchar()!= '\n');
     getchar();
     system("clear\n");
        }
    }


}

void showall()
  {
    if(s.count == 0)
    {
        printf("没有添加班级成绩,请选择1添加后查看\n");
        return ; 
    }
    
    else{

    struct studentmessage temp;
for(int i = 0; i < s.count - 1; i++)
{
    for(int j = 0; j < s.count - 1 - i; j++)
    {
        double sum_j = s.stu[j].score[1] + s.stu[j].score[2] + s.stu[j].score[3] + s.stu[j].score[4] + s.stu[j].score[5];
        double sum_j1 = s.stu[j+1].score[1] + s.stu[j+1].score[2] + s.stu[j+1].score[3] + s.stu[j+1].score[4] + s.stu[j+1].score[5];
       
        if(sum_j < sum_j1)
        {
            temp = s.stu[j];
            s.stu[j] = s.stu[j+1];
            s.stu[j+1] = temp;
        }
    }
}
    int rank = 1;
    for(int i = 0 ; i<s.count;i++)
    {
        double sum1 = 0 ;
        double sum2 = 0 ;
        double sum3 = 0 ;
        double sum4 = 0 ;
        double sum5 = 0 ;

        sum1 += s.stu[i].score[1];
        sum2 += s.stu[i].score[2];
        sum3 += s.stu[i].score[3];
        sum4 += s.stu[i].score[4];
        sum5 += s.stu[i].score[5];
        double sum = sum1+sum2+sum3+sum4+sum5;
       printf("姓名:%-10s\t",s.stu[i].name);
       printf("学号:%-18s ",s.stu[i].ID);
       printf("总分:%10.2f ",sum);
       printf("排名:%4d\n",rank);
       rank++;
    }


    printf("————每个科目平均分为————\n");
    double sum1 = 0 ;
    double sum2 = 0 ;
    double sum3 = 0 ;
    double sum4 = 0 ;
    double sum5 = 0 ;

    for(int i = 0;i<s.count;i++)
    {
        sum1 += s.stu[i].score[1];
        sum2 += s.stu[i].score[2];
        sum3 += s.stu[i].score[3];
        sum4 += s.stu[i].score[4];
        sum5 += s.stu[i].score[5];
    }
    
    double sum = sum1+sum2+sum3+sum4+sum5;
    printf("语文的平均分为:%8.2f \n",sum1/s.count);
    printf("数学的平均分为:%8.2f \n",sum2/s.count);
    printf("英语的平均分为:%8.2f \n",sum3/s.count);
    printf("物理的平均分为:%8.2f \n",sum4/s.count);
    printf("化学的平均分为:%8.2f \n",sum5/s.count);
    printf("总分的平均分为:%8.2f \n",sum/s.count);

    printf("\n");
    printf("低于语文平均分成绩的学生： ");
    for(int i = 0 ; i<s.count ; i++)
    {  
        if(s.stu[i].score[1]<sum1/s.count)
        printf("%s ",s.stu[i].name);
    }

    printf("\n");
    printf("低于数学平均分成绩的学生： ");
    for(int i = 0 ; i<s.count ; i++)
    {  
        if(s.stu[i].score[2]<sum2/s.count)
        printf("%s ",s.stu[i].name);
    }

    printf("\n");
    printf("低于英语平均分成绩的学生： ");
    for(int i = 0 ; i<s.count ; i++)
    {  
        if(s.stu[i].score[3]<sum3/s.count)
        printf("%s ",s.stu[i].name);
    }

    printf("\n");
    printf("低于物理平均分成绩的学生： ");
    for(int i = 0 ; i<s.count ; i++)
    {  
        if(s.stu[i].score[4]<sum4/s.count)
        printf("%s ",s.stu[i].name);
    }

    printf("\n");
    printf("低于化学平均分成绩的学生： ");
    for(int i = 0 ; i<s.count ; i++)
    {  
        if(s.stu[i].score[5]<sum5/s.count)
        printf("%s ",s.stu[i].name);
    }

    printf("\n");

    printf("按任意键继续\n");
    while(getchar()!= '\n');
    getchar();
    system("clear\n");
   }
  }

void is_excellent()
{
    printf("语文成绩大于90分的人为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[1]>90)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("语文成绩不及格的人: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[1]<60)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("\n");
    

    printf("数学成绩大于90分的人为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[2]>90)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("数学成绩不及格的为:  ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[2]<60)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("\n");
    

    printf("英语成绩大于90分的人为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[3]>90)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("英语成绩不及格为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[3]<60)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("\n");
    

    printf("物理成绩大于90分的人为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[4]>90)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("物理成绩不及格的为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[4]<60)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("\n");
    

    printf("化学成绩大于90分的人为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[5]>90)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("化学成绩不及格的为: ");
    for(int i = 0 ; i<s.count;i++)
    {
       if(s.stu[i].score[5]<60)
       printf("%s  ",s.stu[i].name);
    }
    printf("\n");
    printf("按任意键继续\n");
    while(getchar()!= '\n');
    getchar();
    system("clear\n");
    
}

void storageessage()
{
   FILE *fp = fopen("student.dat","wb");
   if(fp !=NULL)
   {
     fwrite(&s.count,sizeof(int),1,fp);
     fwrite(s.stu,sizeof(struct studentmessage),s.count,fp);
     fclose(fp);
     printf("数据保存成功\n");
   }
   else
   {
    printf("文件保存失败，发生错误");
   }

    printf("按任意键继续\n");
    while(getchar()!= '\n');
    getchar();
    system("clear\n");
}

void deletestudentmessage()
{
    int x = lookstudent();

    if(x == -1)
    {
        printf("没有查寻到这个学生\n");
        return;
    }
    else
    {
        for(int i = x ; i < s.count-1 ; i++)
        {
            s.stu[i]=s.stu[i+1];
        }
    }
    printf("删除成功\n");
    s.count--;
}

int main()
{

    FILE *fp = fopen("student.dat","rb");
    if(fp != NULL)
    {
        fread(&s.count,sizeof(int),1,fp);
        fread(s.stu,sizeof(struct studentmessage),s.count,fp);
        fclose(fp);
    }
    else
    {
        s.count=0;
    }

    showmenu();
    int x ;

    while(1)
{
    choice();
    scanf("%d",&x);
  
    switch (x)
    {
      case 0:
      printf("欢迎下次使用\n");
      return 0;

      case 1 :addstudent();
      break;

      case 2:lookstudentmessage();
      break;

      case 3:revisestudentmessage();
      break;

      case 4:showall();
      break;

      case 5:is_excellent();
      break;

      case 6:storageessage();
      break;

      case 7:deletestudentmessage();
      break;

      default:
      printf("输入错误\n");
    }
}
    








}