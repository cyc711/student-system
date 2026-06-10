#include<stdio.h>
#include<string.h>
#include<stdlib.h>


//教师密码:   li 123456

 
struct student{
	int num;                           //学号 
	char name[10];                     //姓名 
	char sex[10];                      //性别 
	float chinese,math,english,average;//语数英三科成绩和平均成绩 
}stu[100];
struct teacher{     				//教师登录 
	char username[20];
	char password[20];
};
int count=0;

//账号密码验证 
int check(struct teacher *ptea){
	FILE *fp;
	char use[30],use1[30],pwd[30];
	int ch=0;
	strcpy(use,ptea->username);
	strcpy(pwd,ptea->password);
	
	strcat(use," ");strcat(use,pwd);strcat(use,"\n");
	if((fp=fopen("教师账号密码.txt","r"))==NULL){
		printf("未录入教师账号信息\n");
		exit(0); 
	}
	while(!feof(fp)){
		fgets(use1,30,fp);
		if(strcmp(use,use1)==0){
			ch=1;
			break;
		}
	}
	if(fclose(fp)){
		printf("文件无法关闭");
		exit(0); 
	}
	return ch;
}

//教师登录 
void login(){
	struct teacher tea; 
	printf("\n");
	printf(">>>请输入用户名:"); scanf("%s",tea.username);
	printf(">>>请输入密码:"); scanf("%s",tea.password);
	if(check(&tea)==1){
		printf("\n");
	 	printf("\t\t        >>>>>>>>>>登陆成功，%s老师您好<<<<<<<<<<       \n",tea.username);
	 	printf("\n");
	}
		
	else{
		printf("登录失败，请确认用户名或密码是否输入正确！\n");
		printf("\n"); 
		login(); 
	}
		
}

//学生成绩管理系统功能菜单
void menu_student(){
	printf("\n"); 
	printf("\t\t * * * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    printf("\t\t *              欢迎进入学生成绩管理系统             *\n");
    printf("\t\t *          ---------------------------------        *\n");
    printf("\t\t *              >>>>>>>二级菜单<<<<<<<               *\n");
    printf("\t\t *                1.输入学生成绩信息                 *\n");//如果输入学号相同的成绩信息，可以选择是否覆盖原有成绩信息 
    printf("\t\t *                2.查询学生成绩信息                 *\n");//可按学生姓名和学生学号查询 
    printf("\t\t *                3.学生成绩排序名单                 *\n");//可按学生学号和平均成绩排序 
    printf("\t\t *                4.修改学生成绩信息                 *\n");//修改成绩后可确认是否修改 
    printf("\t\t *                5.删除学生成绩信息                 *\n");//删除时可确认是否删除，并将删除后的成绩信息存入一个新的文件 还有一键删除功能 
	printf("\t\t *                6.统计人数并输出名单               *\n");
	printf("\t\t *                7.导出学生成绩信息                 *\n");//可以在导出时自定义文件名称 
    printf("\t\t *                0.返回上级菜单                     *\n");
    printf("\t\t * * * * * * * * * * * * * * * * * * * * * * * * * * *\n");
}

//输入学生成绩信息
void input_student(){
	int i;
	char x,v;		
    printf("请输入该同学的学号：");scanf("%d",&stu[count].num);
	printf("请输入该同学的姓名：");scanf("%s",stu[count].name);
	printf("请输入该同学的性别：");scanf("%s",stu[count].sex);
	printf("请输入该同学的语文成绩：");scanf("%f",&stu[count].chinese);
	printf("请输入该同学的数学成绩：");scanf("%f",&stu[count].math);
	printf("请输入该同学的英语成绩：");scanf("%f",&stu[count].english);
	stu[count].average=(stu[count].chinese+stu[count].math+stu[count].english)/3.0;//计算三科平均成绩 
	
	
	for(i=0;i<count;i++){
		if(stu[i].num==stu[count].num){
			printf("\n");
			printf("\t\t                系统内已有该同学成绩信息！                \n");
			printf("\n");
			printf("\t\t   >>>>>>>>>>>>>该同学原先的成绩信息如下<<<<<<<<<<<<<     \n");
			printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n"); 
			printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
			printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);           
			printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n");
			printf(">>>>>是否覆盖原有成绩信息？（y/n）：");
			getchar();   //接收上一个输入语句后的回车符号
			scanf("%c",&v);
			if(v=='y'){
				stu[i].num=stu[count].num;
				strcpy(stu[i].name,stu[count].name);
				strcpy(stu[i].sex,stu[count].sex);
				stu[i].chinese=stu[count].chinese;
				stu[i].math=stu[count].math;
				stu[i].english=stu[count].english;
				stu[i].average=stu[count].average;
				break;
			}
			else return;
		}
	}
	if(i==count) count++;	
	printf(">>>>>>>>>输入成功<<<<<<<<<\n");
	printf("\n");
	
			
	printf(">>>>>是否继续输入下一个学生成绩信息？（y/n）：");    //询问是否确认继续添加 
	getchar();   //接收上一个输入语句后的回车符号
	scanf("%c",&x);
	if(x=='y') {
		input_student();
	}
	else {
		printf("\n");
		printf("\t>>>>>已退出输入学生成绩信息功能<<<<<\n");
		printf("\n");
		return;
	}

}

//查询学生成绩信息
void find_student(){
	int i,a,c,flag=0;
	char b[10];
	if(count==0){
		printf("未输入任何学生成绩信息！\n"); 
	}
	else{
		printf("\t\t   * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf("\t\t   *          >>>>>>>>>>查询方式<<<<<<<<<<         *\n");
    	printf("\t\t   *                1.输入姓名查询                 *\n");
    	printf("\t\t   *                2.输入学号查询                 *\n");
    	printf("\t\t   *                3.返回上级菜单                 *\n");
    	printf("\t\t   * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf(">>>>>请选择查询方式："); 
    	scanf("%d",&a);	
    	switch(a){
    	case 1:{
			printf("请输入需要查询的学生姓名：");
			scanf("%s",&b);
			for(i=0;i<count;i++){
				if(strcmp(stu[i].name,b)==0){
					flag=1;
					break;
				}
			}
			if(flag){
				printf(">>>>>>>>>>查询成功<<<<<<<<<<       \n");
				printf("    该学生成绩信息如下：\n");
				printf("    - - - - - - - - - - \n");
				printf("   |学号：%d	       |\n",stu[i].num);
				printf("   |姓名：%s	  |\n",stu[i].name);
				printf("   |性别：%s	       |\n",stu[i].sex);
				printf("   |语文成绩：%.2f    |\n",stu[i].chinese);
				printf("   |数学成绩：%.2f    |\n",stu[i].math);
				printf("   |英语成绩：%.2f    |\n",stu[i].english);
				printf("   |平均成绩：%.2f    |\n",stu[i].average);
				printf("    - - - - - - - - - - \n");
			}
			else {
				printf("\n");
				printf("\t\t     >>>>>>>>>>未查询到该学生成绩信息<<<<<<<<<<       \n");
				printf("\n");
			}			
		}break;
		
		case 2:{
			printf("请输入需要查询的学生学号：");
			scanf("%d",&c);
			for(i=0;i<count;i++){
				if(stu[i].num==c){
					flag=1;
					break;
				}
			}
			if(flag){
				printf(">>>>>>>>>>查询成功<<<<<<<<<<       \n");
				printf("    该学生成绩信息如下：\n");
				printf("    - - - - - - - - - - \n");
				printf("   |学号：%d	       |\n",stu[i].num);
				printf("   |姓名：%s	       |\n",stu[i].name);
				printf("   |性别：%s	       |\n",stu[i].sex);
				printf("   |语文成绩：%.2f    |\n",stu[i].chinese);
				printf("   |数学成绩：%.2f    |\n",stu[i].math);
				printf("   |英语成绩：%.2f    |\n",stu[i].english);
				printf("   |平均成绩：%.2f    |\n",stu[i].average);
				printf("    - - - - - - - - - - \n");
			}
			else {
				printf("\n");
				printf("\t\t     >>>>>>>>>>未查询到该学生成绩信息<<<<<<<<<<       \n");
				printf("\n");
			}		
		}break;
		case 3:return; 
		default:{
			printf("\n");
			printf("\t\t       >>>>>>>>>>输入有误，请重新选择<<<<<<<<<<       \n");
			printf("\n");
			system("pause");
			system("cls");
			find_student();			
		}break;
	}
	}
}

//学生成绩排序名单
void sort_student(){
	int i,j,d,index;
	if(count==0){
		printf("未输入任何学生成绩信息！\n"); 
	}
	else{
		printf("\t\t   * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf("\t\t   *         >>>>>>>>>>排序方式<<<<<<<<<<          *\n");
    	printf("\t\t   *             1.通过学生学号排序                *\n");
    	printf("\t\t   *             2.通过平均成绩排序                *\n");
    	printf("\t\t   *             3.返回上级菜单                    *\n");
    	printf("\t\t   * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf(">>>>>请选择排序方式：");
    	scanf("%d",&d);
    	switch(d){
    	case 1:{
    		struct student temp;                  //调用选择排序法 
    		for(i=0;i<count-1;i++){
    			index=i;
    			for(j=i+1;j<count;j++)
    				if(stu[j].num<stu[index].num) //按学号从小到大排序 
    				index=j;
    		temp=stu[index];
    		stu[index]=stu[i];
    		stu[i]=temp;
			}
			printf("\t\t  >>>>>>>>>>>>>通过学生学号排序后的成绩单<<<<<<<<<<<<<     \n");
			printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n");  
			printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
			for(i=0;i<count;i++){
				printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);           			
			}
			printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n");
		}break;
		
		case 2:{
			struct student temp;                          //调用选择排序法
    		for(i=0;i<count-1;i++){
    			index=i;
    			for(j=i+1;j<count;j++)
    				if(stu[j].average>stu[index].average) //按平均成绩从大到小排序 
    				index=j;
    		temp=stu[index];
    		stu[index]=stu[i];
    		stu[i]=temp;
			}
			printf("\t\t  >>>>>>>>>>>>>通过平均成绩排序后的成绩单<<<<<<<<<<<<<     \n");  
			printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n");  
			printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
			for(i=0;i<count;i++){
				printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);           			
			}
			printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n");
		}break;
		case 3:return;
		default:{
			printf("\n");
			printf("\t\t       >>>>>>>>>>输入有误，请重新选择<<<<<<<<<<       \n");
			printf("\n");
			system("pause");
			system("cls");
			sort_student();			
		}break;
		}
	}
}

//修改学生成绩信息
void modify_student(){
	int i,e;
	char q;
	struct student temp;
	if(count==0){
		printf("未输入任何学生成绩信息！\n"); 
	}
	else{
		printf("请输入需要修改成绩信息的学生学号：");
		scanf("%d",&e); 
		for(i=0;i<count;i++){
			if(stu[i].num==e){
				printf("\t\t>>>>>>>>>>>>>该同学原先的成绩信息如下<<<<<<<<<<<<<     \n");
				printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count); 
				printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
				printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);           
				printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count);
				
				printf("请输入修改后的学号：");scanf("%d",&temp.num);
				printf("请输入修改后的姓名：");scanf("%s",temp.name);
				printf("请输入修改后的性别：");scanf("%s",temp.sex);
				printf("请输入修改后的语文成绩：");scanf("%f",&temp.chinese);
				printf("请输入修改后的数学成绩：");scanf("%f",&temp.math);
				printf("请输入修改后的英语成绩：");scanf("%f",&temp.english);
				temp.average=(temp.chinese+temp.math+temp.english)/3.0;

				printf("\t\t>>>>>>>>>>>>>该同学修改后的成绩信息如下<<<<<<<<<<<<<     \n");
				printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count); 
				printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
				printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",temp.num,temp.name,temp.sex,temp.chinese,temp.math,temp.english,temp.average);           
				printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count);	
					
				printf("请确认是否修改该学生成绩信息？（y/n）：");//询问是否确认修改 
				getchar();//接收上一个输入语句后的回车符号
				scanf("%c",&q);
				if(q=='y'){
					stu[i].num=temp.num;
					strcpy(stu[i].name,temp.name);
					strcpy(stu[i].sex,temp.sex);
					stu[i].chinese=temp.chinese;
					stu[i].math=temp.math;
					stu[i].english=temp.english;
					stu[i].average=temp.average;
					printf("\n");
					printf("\t\t      >>>>>>>>>>已成功修改该学生成绩信息<<<<<<<<<<       \n");
					printf("\n");
					return;
				}
				else {
					printf("\n");
					printf("\t\t     >>>>>未修改该学生成绩信息，将返回上级菜单<<<<<       \n");
					printf("\n");
					return;
				}				
			}
		}
		printf("\n");
		printf("\t\t    >>>>>>>>>>未查询到该学生信息，请确认输入学号是否准确<<<<<<<<<<       \n");
		printf("\n");	 
	}
}

//删除学生成绩信息
void delete_student(){
	int i,j,f,o;
	char p,t;
	struct student temp;
	FILE *fp=NULL;
	if(count==0){
		printf("未输入任何学生成绩信息！\n");
	}
	else{
		
		printf("\t\t   * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf("\t\t   *          >>>>>>>>>>删除方式<<<<<<<<<<         *\n");
    	printf("\t\t   *              1.输入学号进行删除               *\n");
    	printf("\t\t   *              2.删除所有学生成绩               *\n");
    	printf("\t\t   *              3.返回上级菜单                   *\n");
    	printf("\t\t   * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf(">>>>>请选择删除方式："); 
    	scanf("%d",&o);	
		switch(o){
			case 1:{
				printf("请输入需要删除成绩信息的学生学号：");
				scanf("%d",&f);
		
				for(i=0;i<count;i++){
					if(stu[i].num==f){
						printf("\t\t>>>>>>>>>>>>>该同学原先的原先成绩信息如下<<<<<<<<<<<<<     \n");
						printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count); 
						printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
						printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);           
						printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count);
				
						printf("请确认是否删除该学生成绩信息？（y/n）：");//询问是否确认删除 
						getchar();//接收上一个输入语句后的回车符号
						scanf("%c",&p);
						if(p=='y'){	
							count--;
					
							temp.num=stu[i].num;			//将要删除的信息传入temp中 
							strcpy(temp.name,stu[i].name);
							strcpy(temp.sex,stu[i].sex);
							temp.chinese=stu[i].chinese;
							temp.math=stu[i].math;
							temp.english=stu[i].english;
							temp.average=stu[i].average;
				
							fp=fopen("已删除学生成绩信息.csv","w"); //导出已删除成绩信息到文件中 
							fprintf(fp,"%d,%s,%s,%.2f,%.2f,%.2f,%.2f\n",temp.num,temp.name,temp.sex,temp.chinese,temp.math,temp.english,temp.average);
							fclose(fp);
							
							for(j=i;j<count;j++){
								stu[j].num=stu[j+1].num;
								strcpy(stu[j].name,stu[j+1].name);
								strcpy(stu[j].sex,stu[j+1].sex);
								stu[j].chinese=stu[j+1].chinese;
								stu[j].math=stu[j+1].math;
								stu[j].english=stu[j+1].english;
							}
							printf("\n");
							printf("\t\t    >>>>>>>>>>已成功删除该学生成绩信息<<<<<<<<<<       \n");
							printf("\n");
							return;	
						}
						else {
							printf("\n");
							printf("\t\t     >>>>>未删除该学生成绩信息，将返回上级菜单<<<<<    \n");
							printf("\n");
							return;
						}
				
					}
				}
				printf("\n");
				printf("\t\t    >>>>>>>未查询到该学生成绩信息，无法删除<<<<<<<       \n");
				printf("\n");
		}break;
		
		case 2:{
			printf("\n");
			printf("\t\t          >>>>>>>>>危险操作！！！<<<<<<<<<       \n");
			printf("\n");
			printf("请确认是否删除所有学生成绩信息？（y/n）：");//询问是否确认清空
			getchar();//接收上一个输入语句后的回车符号
			scanf("%c",&t);
			if(t=='y'){
				
				fp=fopen("一键删除的学生成绩信息.csv","w");
				for (i=0;i<count;i++)
					fprintf(fp,"%d,%s,%s,%.2f,%.2f,%.2f,%.2f\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);
				fclose(fp);
				count=0;
				printf("\n");
				printf("\t\t    >>>>>>>>>>已成功清空所有学生成绩信息<<<<<<<<<<       \n");
				printf("\n");
				return;
			}
			else {
				printf("\n");
				printf("\t\t      >>>>>未执行清空操作，将返回上级菜单<<<<<    \n");
				printf("\n");
				return;
			}	
		}break;
		case 3:return;
		default:{
			printf("\n");
			printf("\t\t       >>>>>>>>>>输入有误，请重新选择<<<<<<<<<<       \n");
			printf("\n");
			system("pause");
			system("cls");
			delete_student();			
		}break;
		}
	}
}


//统计人数并输出名单
void output_student(){
	int i;
	if(count==0){
		printf("未输入任何学生成绩信息！\n"); 
	}
	else{
		printf("\t\t本次操作已录入%d名学生成绩信息，名单如下：\n",count);
		printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count);		
		printf("\t\t|学号\t姓名\t性别\t语文\t数学\t英语\t平均分|\n");
		for(i=0;i<count;i++){
		printf("\t\t|%d\t%s\t%s\t%.2f\t%.2f\t%.2f\t%.2f |\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);     
	}
		printf("\t\t - - - - - - - - - - - - - - - - - - - - - - - - - - -\n",count);
}
}

//导出学生成绩信息
void excel_student(){
	int i;
	char ch[20]; 
	printf(">>>>>请输入要导出的文件名称（xxx.csv/xxx.txt）：");
	getchar();//接收上一个输入语句后的回车符号
	gets(ch);
	FILE *fp=NULL;	
	fp=fopen(ch,"w");
	for (i=0;i<count;i++)
		fprintf(fp,"%d,%s,%s,%.2f,%.2f,%.2f,%.2f\n",stu[i].num,stu[i].name,stu[i].sex,stu[i].chinese,stu[i].math,stu[i].english,stu[i].average);
	fclose(fp);
	printf("\n");
	printf("\t\t    >>>>>>>>>>已成功导出学生成绩信息<<<<<<<<<<       \n");
	printf("\n"); 
} 

//读取文件到数组中
void read_student(){
	int i=0;
	FILE *fp;
	fp=fopen("test.csv","r+");
	if(fp==NULL){
		printf("\n");
		printf("\t\t >>>>>>>>>>未录入学生成绩信息，请按1进行输入<<<<<<<<<<       \n");
		printf("\n");
		return;
	}
	while(!feof(fp)){
		fscanf(fp,"%d,%s,%s,%.2f,%.2f,%.2f,%.2f\n",&stu[i].num,stu[i].name,stu[i].sex,&stu[i].chinese,&stu[i].math,&stu[i].english,&stu[i].average);
		i++;
		count++;
	}
	fclose(fp);
}

//主程序
int main(void)
{
	int choice1,choice2,g=1,k=1,h;
	system("color F1");//白底蓝色 
	
	while(k){
		printf("\n"); 
		printf("\t\t * * * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf("\t\t *              欢迎进入学生成绩管理系统             *\n");
    	printf("\t\t *          ---------------------------------        *\n");
    	printf("\t\t *             >>>>>>>一级菜单<<<<<<<                *\n");
    	printf("\t\t *                   1.登录系统                      *\n");
    	printf("\t\t *                   0.退出系统                      *\n");
    	printf("\t\t * * * * * * * * * * * * * * * * * * * * * * * * * * *\n");
    	printf(">>>>>请选择功能："); 
  		scanf("%d",&choice1);
  		switch(choice1){
  			case 1:{
  				login();
  				system("pause");
				system("cls");
				read_student();
  				while(g){
					menu_student();
					printf(">>>>>请选择功能："); 
  					scanf("%d",&h);
  					printf("\n");
  					switch(h){
  						case 1:{printf(">>>>>进入输入学生成绩信息功能<<<<<\n");input_student();system("pause");}break; 			
  						case 2:{find_student();system("pause");}break;
  						case 3:{sort_student();system("pause");}break;
  						case 4:{modify_student();system("pause");}break;
  						case 5:{delete_student();system("pause");}break;
  						case 6:{output_student();system("pause");}break;
  						case 7:{excel_student();system("pause");}break;
  						case 0:g=0;break;
  						default:{printf("\t\t      >>>>>>>>>>输入有误，请重新选择<<<<<<<<<<       \n");system("pause");}break; 			
		  			}system("cls");
				}				
			}break;
			case 0:k=0;break;
			default:{printf("\t\t    >>>>>>>>>>输入有误，请重新选择<<<<<<<<<<       \n");system("pause");}break;						
			  }
		  }
		printf("\n"); 
		printf("\t\t      >>>>>>>>>>已成功退出学生成绩管理系统<<<<<<<<<<       \n");
		return 0;
}
	
	
	
