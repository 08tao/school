#include <stdio.h>
#include <string.h>
#define MAX_STU 100

// 考生结构体（贴合文档字段）
struct stu {
    char s[25];       // 准考证号（至少10位，第10位判断文理）
    char name[20];    // 姓名
    int yu;           // 语文
    int shu;          // 数学
    int ying;         // 外语
    int zong;         // 综合
    int total;        // 总分
    char rankStr[10]; // 排名文字："1-3"文科第3 / "5-2"理科第2
};

struct stu stus[MAX_STU];
int cnt = 0;         // 当前考生总数

// 函数声明
void inputStu();    // 1 批量输入考生
void modifyStu();   // 2 修改考生信息
void delStu();      // 3 删除考生
void rankStu();     // 4 文理分组排名（核心功能，按文档规则）
void queryStu();    // 5 准考证查询
void addStu();      // 6 单个添加考生

int main()
{
    int act;
    while (1)
    {
        printf("········高考成绩排名系统········\n");
        printf("1. 考生信息输入\n");
        printf("2. 考生信息修改\n");
        printf("3. 考生信息删除\n");
        printf("4. 进行排名\n");
        printf("5. 考生信息查询\n");
        printf("6. 考生信息添加\n");
        printf("0. 退出系统\n");
        printf("································\n");
        printf("请输入你的操作选项：");
        scanf("%d", &act);

        switch (act)
        {
            case 1: inputStu(); break;
            case 2: modifyStu(); break;
            case 3: delStu(); break;
            case 4: rankStu(); break;
            case 5: queryStu(); break;
            case 6: addStu(); break;
            case 0: printf("系统退出！\n"); return 0;
            default: printf("选项错误，请重新输入！\n");
        }
        printf("\n按回车继续...");
        getchar(); getchar();
    }
    return 0;
}

// 1 批量录入考生
void inputStu()
{
    int n, i;
    printf("请输入要录入考生数量：");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        if (cnt >= MAX_STU)
        {
            printf("考生存储已满！\n");
            return;
        }
        printf("====第%d位考生====\n", cnt + 1);
        printf("准考证号(至少10位，第10位1文科/5理科)：");
        scanf("%s", stus[cnt].s);
        // 校验准考证长度
        if (strlen(stus[cnt].s) < 10)
        {
            printf("准考证长度不足10位！该考生录入失败\n");
            continue;
        }
        printf("姓名：");
        scanf("%s", stus[cnt].name);
        printf("语文 数学 外语 综合：");
        scanf("%d%d%d%d", &stus[cnt].yu, &stus[cnt].shu, &stus[cnt].ying, &stus[cnt].zong);
        stus[cnt].total = stus[cnt].yu + stus[cnt].shu + stus[cnt].ying + stus[cnt].zong;
        strcpy(stus[cnt].rankStr, "未排名");
        cnt++;
    }
    printf("批量录入完成！");
}

// 6 新增单个考生
void addStu()
{
    if (cnt >= MAX_STU)
    {
        printf("考生存储已满！\n");
        return;
    }
    printf("====新增考生====\n");
    printf("准考证号(至少10位，第10位1文科/5理科)：");
    scanf("%s", stus[cnt].s);
    if (strlen(stus[cnt].s) < 10)
    {
        printf("准考证长度不足10位！\n");
        return;
    }
    printf("姓名：");
    scanf("%s", stus[cnt].name);
    printf("语文 数学 外语 综合：");
    scanf("%d%d%d%d", &stus[cnt].yu, &stus[cnt].shu, &stus[cnt].ying, &stus[cnt].zong);
    stus[cnt].total = stus[cnt].yu + stus[cnt].shu + stus[cnt].ying + stus[cnt].zong;
    strcpy(stus[cnt].rankStr, "未排名");
    cnt++;
    printf("添加成功！");
}

// 2 修改考生（准考证查找）
void modifyStu()
{
    char id[25];
    int i, flag = 0;
    printf("输入待修改考生准考证号：");
    scanf("%s", id);
    for (i = 0; i < cnt; i++)
    {
        if (strcmp(stus[i].s, id) == 0)
        {
            flag = 1;
            printf("找到考生【%s】%s，请重新录入成绩\n", stus[i].s, stus[i].name);
            printf("语文 数学 外语 综合：");
            scanf("%d%d%d%d", &stus[i].yu, &stus[i].shu, &stus[i].ying, &stus[i].zong);
            stus[i].total = stus[i].yu + stus[i].shu + stus[i].ying + stus[i].zong;
            strcpy(stus[i].rankStr, "未排名"); // 修改后清空排名，需要重新排名
            printf("修改成功！");
            break;
        }
    }
    if (!flag) printf("未找到该准考证考生！");
}

// 3 删除考生
void delStu()
{
    char id[25];
    int i, j, flag = 0;
    printf("输入待删除考生准考证号：");
    scanf("%s", id);
    for (i = 0; i < cnt; i++)
    {
        if (strcmp(stus[i].s, id) == 0)
        {
            flag = 1;
            for (j = i; j < cnt - 1; j++)
                stus[j] = stus[j + 1];
            cnt--;
            printf("删除成功！");
            break;
        }
    }
    if (!flag) printf("未找到该准考证考生！");
}

// ==========【核心排名函数，严格按文档规则】==========
void rankStu()
{
    int i, j;
    struct stu temp;
    // 第一步：冒泡排序，使用文档给的双精度key作为排序依据
    for (i = 0; i < cnt - 1; i++)
    {
        for (j = 0; j < cnt - 1 - i; j++)
        {
            char c1 = stus[j].s[9];   // 准考证第10位（数组下标9，从1开始数第10位）
            char c2 = stus[j+1].s[9];
            double key1, key2;
            // 计算key：文档公式
            if (c1 == '1'){ // 文科key
                key1 = stus[j].total + stus[j].yu*0.001 + stus[j].zong*1e-6 + stus[j].shu*1e-9 + stus[j].ying*1e-12;
            }else{ //理科 c1=='5'
                key1 = stus[j].total + stus[j].shu*0.001 + stus[j].zong*1e-6 + stus[j].yu*1e-9 + stus[j].ying*1e-12;
            }
            if (c2 == '1'){
                key2 = stus[j+1].total + stus[j+1].yu*0.001 + stus[j+1].zong*1e-6 + stus[j+1].shu*1e-9 + stus[j+1].ying*1e-12;
            }else{
                key2 = stus[j+1].total + stus[j+1].shu*0.001 + stus[j+1].zong*1e-6 + stus[j+1].yu*1e-9 + stus[j+1].ying*1e-12;
            }
            // 同科类才比较交换，不同文理不互相排序
            if(c1 == c2 && key1 < key2){
                temp = stus[j];
                stus[j] = stus[j+1];
                stus[j+1] = temp;
            }
        }
    }
    // 第二步：分别统计文科、理科名次，生成 "1-xx" "5-xx"
    int wRank = 1, lRank = 1;
    for(i=0;i<cnt;i++)
    {
        char type = stus[i].s[9];
        if(type == '1')
        {
            sprintf(stus[i].rankStr, "1-%d", wRank);
            wRank++;
        }
        else if(type == '5')
        {
            sprintf(stus[i].rankStr, "5-%d", lRank);
            lRank++;
        }
        else
        {
            strcpy(stus[i].rankStr, "文理标识错误");
        }
    }
    // 输出排名表
    printf("=====排名完成！=====\n");
    printf("【文科排名 标识1-xx | 理科排名标识5-xx】\n");
    printf("准考证\t\t姓名\t总分\t语文\t数学\t外语\t综合\t名次\n");
    for(i=0;i<cnt;i++)
    {
        printf("%s\t%s\t%d\t%d\t%d\t%d\t%d\t%s\n",
               stus[i].s, stus[i].name, stus[i].total,
               stus[i].yu, stus[i].shu, stus[i].ying, stus[i].zong,
               stus[i].rankStr);
    }
}

// 5 准考证查询
void queryStu()
{
    char id[25];
    int i, flag = 0;
    printf("输入查询准考证号：");
    scanf("%s", id);
    for (i = 0; i < cnt; i++)
    {
        if (strcmp(stus[i].s, id) == 0)
        {
            flag = 1;
            printf("====考生信息详情====\n");
            printf("准考证号：%s\n姓名：%s\n", stus[i].s, stus[i].name);
            printf("语文：%d  数学：%d  外语：%d  综合：%d\n", stus[i].yu, stus[i].shu, stus[i].ying, stus[i].zong);
            printf("总分：%d\n排名：%s\n", stus[i].total, stus[i].rankStr);
            char t = stus[i].s[9];
            if(t == '1') printf("考生类别：文科\n");
            else if(t == '5') printf("考生类别：理科\n");
            else printf("文理识别异常\n");
            break;
        }
    }
    if (!flag) printf("没有找到该考生！");
}
