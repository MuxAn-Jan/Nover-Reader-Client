#include "my.h"
#define REGISTER 1
#define LOGIN 2
#define BOOKLIST 3
#define BOOKDETAIL 4
#define BOOKSEARCH 5
#define CHAPTER 6
#define PROCHAPTER 7
#define NEXTCHAPTER 8
#define SAVEREADPRO 9
#define READHIS 10
#define STARTREAD 11
#define PUTBOOK 12
#define GETBOOK 13
typedef struct
{
	int type;
	char username[30];
	char passwd[30];
	int bookid;
	char bookname[20];
	char bookauthor[20];
	char bookintro[200];
	char bookcontent[500];
	int chapterid;
	char chaptertitle[20];
	int readpos;
	char path[50];
	int status;
}MSG;
MSG s;
int sockfd;
void showInterface();
void showMenu();
void getBookList();
void doSerch();
void doReadBook();
void doReadHis();
void doPutBook();
void doGetBook();
void doReadHis();
void doReigsterRequst()
{
	s.type = REGISTER;
	printf("请输入要注册的账号和密码:\n");
	scanf("%s%s",s.username,s.passwd);
	send(sockfd,&s,sizeof(s),0);
	recv(sockfd,&s,sizeof(s),0);
	if(s.status==1)
	{
		printf("注册成功!\n");
	}
	else if(s.status==-1)
	{
		printf("用户名存在!\n");
	}
}
void doLoginRequest()
{
	memset(&s,0,sizeof(s));
	s.type = LOGIN;
	printf("请输入您的账号和密码:\n");
	scanf("%s%s",s.username,s.passwd);
	send(sockfd,&s,sizeof(s),0);
	recv(sockfd,&s,sizeof(s),0);
	if(s.status == 1)
	{
		printf("登录成功!\n");
		while(1)
		{
			showMenu();
			int choice;
			scanf("%d",&choice);
			switch(choice)
			{
			case 1:
	 			getBookList();
	 			break;
			case 2:
				doSerch();
				break;
			case 3:
				doReadBook();
				break;
			case 4:
				doReadHis();
				break;
			case 5:
				doPutBook();
				break;
			case 6:
				doGetBook();
				break;
			case 7:
				printf("时常阅读，相伴时光!\n");
				exit(-1);
			}
		}
	}
	else if(s.status== -1)
	{
		printf("用户名不存在!\n");
	}
	else if(s.status == -2)
	{
		printf("密码错误!\n");
	}

}
void getBookList()
{
	s.type = BOOKLIST;
	send(sockfd,&s,sizeof(s),0);
	recv(sockfd,&s,sizeof(s),0);
	int bookcount = s.status;
	printf("书城总计%d本书:\n",bookcount);
	while(1)
	{
		recv(sockfd,&s,sizeof(s),0);
		if(s.status==0)
		{
			break;
		}
		else
		{
			printf("bookid:%d bookname:%s author:%s\n",s.bookid,s.bookname,s.bookauthor);
		}
	}	
}
void doSerch()
{
	s.type = BOOKSEARCH;
	printf("请输入要查找的书名或者作者!\n");
	printf("书名按1 作者按2\n");
	scanf("%d",&s.status);
	if(s.status==1)
	{
		printf("输入书名:\n");
		scanf("%s",s.bookname);
	}
	else if(s.status==2)
	{
		printf("输入作者:\n");
		scanf("%s",s.bookauthor);
	}
	send(sockfd,&s,sizeof(s),0);
	while(1)
	{	
		recv(sockfd,&s,sizeof(s),0);
		if(s.status == 0)
		{
			break;
		}
		else if(s.status == 1)
		{
			printf("bookname:%s bookauthor:%s bookintro:%s\n",s.bookname,s.bookauthor,s.bookintro);
		}
	}
}
void doReadBook()
{
    s.type = STARTREAD;
    printf("要查看的书籍id\n");
	scanf("%d",&s.bookid);
	printf("输入要查看的章节id\n");
    scanf("%d", &s.chapterid);
    send(sockfd, &s, sizeof(s), 0);
    recv(sockfd, &s, sizeof(s), 0);
    printf("%s\n",s.chaptertitle);
	printf("%s\n",s.bookcontent);
	if(s.chapterid>0)
	{	
		char c;
		while(1)
		{	printf("返回上一章:'w'\n");
			printf("下一章:'s'\n");
			printf("结束阅读:'q'\n");
			scanf("%c",&c);
			if(c=='w')
			{
				s.status = PROCHAPTER;
				s.chapterid -= 1;
				if(s.chapterid<0)
				{
					printf("没有上一章!\n");
					break;
				}
    			send(sockfd, &s, sizeof(s), 0);
    			recv(sockfd, &s, sizeof(s), 0);
    			printf("%s\n",s.chaptertitle);
				printf("%s\n",s.bookcontent);
			}
			else if(c=='s')
			{
				s.status = NEXTCHAPTER;
				s.chapterid += 1;
    			send(sockfd, &s, sizeof(s), 0);
    			recv(sockfd, &s, sizeof(s), 0);
    			printf("%s\n",s.chaptertitle);
				printf("%s\n",s.bookcontent);
			}
			else if(c=='q')
			{
				break;
			}
		}
	}
}
void doReadHis()
{
	s.type = READHIS;
	send(sockfd,&s,sizeof(s),0);
	while(1)
	{
		recv(sockfd,&s,sizeof(s),0);
		if(s.status == 0)
		{
			break;
		}
		else if(s.status == 1)
		{
			printf("%s--%d--%d\n",s.username,s.bookid,s.chapterid);
		}
	}
}
void doPutBook()
{
	printf("创建新的小说:1\n");
	printf("写原有的小说:2\n");
	scanf("%d",&s.status);
	if(s.status==1)
	{	
		s.type = PUTBOOK;
		printf("注册你的笔名:\n");
		scanf("%s",s.bookauthor);
		printf("输入你的书名:\n");
		scanf("%s",s.bookname);
		printf("书的简介:\n");
		scanf("%s",s.bookintro);
		send(sockfd,&s,sizeof(s),0);
		recv(sockfd,&s,sizeof(s),0);
		if(s.status == 3)
		{
			printf("添加成功!\n");
		}
	}
	else if(s.status == 2)
	{
		s.type = PUTBOOK;
		printf("准备写书吧，作者大大!\n");
		printf("输入要写的书籍id:\n");
		scanf("%d",&s.bookid);
		char signal;
		printf("开始写书:'w' 退出写书:'q'\n");
		while(1)
		{
 	 		scanf("%c",&signal);
			if(signal == 'w')
			{
				printf("章节id,标题,正文\n");
				scanf("%d",&s.chapterid);
				scanf("%s",s.chaptertitle);
				scanf("%s",s.bookcontent);
				send(sockfd,&s,sizeof(s),0);
				recv(sockfd,&s,sizeof(s),0);
				if(s.status == 4)
				{
					printf("写入成功!\n");
				}
			}
			else if(signal == 'q')
			{
				break;
			}
			printf("继续写:w 退出:q\n");
		}
	}	
}
void doGetBook()
{
	s.type = GETBOOK;
	int i;
	printf("输入想下载的书的id:\n");
	scanf("%d",&s.bookid);
	int start_chapterid;
	int end_chapterid;
	printf("下载的起始章节:\n");
	scanf("%d",&start_chapterid);
	s.chapterid = start_chapterid;
	printf("下载的截止章节:\n");
	scanf("%d",&end_chapterid);
	printf("下载到哪个文件夹(绝对路径):\n");
	char downLoadPath[50] = {0};
	scanf("%s",downLoadPath);
	FILE *f = fopen(downLoadPath,"w");
	if(f==NULL)
	{
		perror("fopen");
		exit(-1);
	}
	int ret;
	for(s.chapterid=start_chapterid;s.chapterid<=end_chapterid;s.chapterid++)
	{
		send(sockfd,&s,sizeof(s),0);
		recv(sockfd,&s,sizeof(s),0);
		if(s.status == 1)
		{
			printf("正在下载:----\n");
		}
		ret = fwrite(s.bookcontent,1,strlen(s.bookcontent),f);
		if(ret<strlen(s.bookcontent))
		{
			perror("fwrite");
			exit(-1);
		}
		else
		{
			printf("%d章节下载完毕\n",s.chapterid);
		}
		fputc('\n',f);
	}
	fclose(f);
	printf("下载完成");
}
int main(int argc, const char *argv[])
{
	if(argc!=3)
	{
		printf("para is wrong!\n");
		exit(-1);
	}
	sockfd = socket(AF_INET,SOCK_STREAM,0);
	if(sockfd==-1)
	{
		perror("socket");
		exit(-1);
	}
	struct sockaddr_in severaddr = {0};
	severaddr.sin_family = AF_INET;
	severaddr.sin_port = htons(atoi(argv[2]));
	severaddr.sin_addr.s_addr = inet_addr(argv[1]);
	int ret = connect(sockfd,(struct sockaddr*)&severaddr,sizeof(severaddr));
	if(ret==-1)
	{
		perror("connect");
		exit(-1);
	}
	while(1)
	{
		int n;
		showInterface();
		scanf("%d",&n);
		switch(n)//对输入请求判断
		{
		case REGISTER:
			doReigsterRequst();
			break;
		case LOGIN:
			doLoginRequest();
			break;
		case 3:
			printf("期待下次相见!\n");
			close(sockfd);
			exit(0);
	    default:
			system("clear");
			printf("无效输入!请重新输入!\n");
			continue;
		}
	}
	close(sockfd);
	return 0;
}
void showInterface()
{
	printf("-------------------------------------\n");
	printf("*         土   豆   小   说         *\n");
	printf("*************************************\n");
	printf("                                     \n");                                   
	printf("    1.注册      2.登录      3.退出   \n");
	printf("                                     \n");                                     
	printf("*************************************\n");
	printf("                                     \n");                                 
	printf("-------------------------------------\n");
	printf("请输入您的选择:\n");
}
void showMenu()
{
	printf("-------------------------------------\n");
	printf("                                     \n");
	printf("      1.查看书城　　　2.搜索书籍　　 \n");
	printf("      3.阅读书籍      4.阅读历史     \n");
	printf("      5.上传小说      6.下载小说　　 \n");
	printf("      7.退出                         \n");
	printf("-------------------------------------\n");
	printf("请输入您的选择:\n");
}
