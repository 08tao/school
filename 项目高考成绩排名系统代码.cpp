#include<stdio.h>
#include<string.h>
struct stu{
char s[20];    //准考证号
char name[20];    //姓名
int yu,shu,ying,zong,total;    //语文，数学，英语，综合，总分
int wen,li;    //文科排名，理科排名
};

struct stu xuesheng[10000000];    //创建结构体的容器

int input(){
  int i;
  int n,m;    //考生人数，准考证验证
  char k;    //文理科判断
  printf("请输入考生人数:");
  scanf("%d",&n);
  while(n--)){
    scanf("%s %s %d %d %d %d",&s,&name,&yu,&shu,&ying,&zong);
    m=strlen(s);    //准考证号长度
    if(m!=14){      //判断准考证号是否符合
      
    }
  }
  return 0;
}
int main(){
  int op;    //操作选项
  printf("········高考成绩排名系统········\n");
  printf("1. 考生信息输入\n");
  printf("2. 考生信息修改\n");
  printf("3. 考生信息删除\n");
  printf("4. 进行排名\n");
  printf("5. 考生信息查询\n");
  printf("6. 考生信息添加\n");
  printf("0. 退出系统\n");
  printf("······························\n");
  printf("请输入你的操作选项\n");
  scanf("%d",&op);
  if(op==1) 
}
