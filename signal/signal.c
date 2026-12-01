#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

#if 0
int main()
{
		printf("Hello\n");
		return 0;
}
#endif

#if 0
int main()
{
		int *ptr = NULL;
		printf("Hello\n");
		*ptr = 123;
		return 0;
}
#endif

#if 0
int main()
{
		int x = 10, y = 0, z;
		printf("Hello\n");
		z = x / y;
		return 0;
}
#endif

#if 0
int main()
{
		int *ptr;
		ptr = malloc(4);
		printf("Hello\n");
		free(ptr);
		free(ptr);
		return 0;
}
#endif

#if 0
int main()
{
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
}
int main()
{
		signal(SIGINT, my_function);
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
		exit(1);
}
int main()
{
		signal(SIGSEGV, my_function);
		printf("PID : %d\n", getpid());
		int *ptr = NULL;
		*ptr = 1234;
		return 0;
}
#endif

#if 0
int count;
void my_function(int signum)
{
		count++;
		printf("Count : %d\n", count);
		printf("Got Signal : %d\n", signum);
		if (count == 5)
		{
				//signal(SIGINT, SIG_DFL);
				signal(SIGINT, SIG_IGN);
		}
}
int main()
{
		signal(SIGINT, my_function);
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
}
int main()
{
		signal(SIGUSR1, my_function);
		signal(SIGUSR2, my_function);
		printf("PID : %d\n", getpid());
		while (1)
		{
				pause();
				//printf("Hello\n");
		}
		return 0;
}
#endif

#if 0
struct sigaction new, old;
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
}
int main()
{
		new.sa_handler = my_function;
		sigaction(SIGINT, &new, NULL);
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
int count;
struct sigaction new, old;
void new_function(int signum)
{
		printf("Now i am in New Handler\n");
		old.sa_handler = SIG_DFL;
		sigaction(SIGINT, &old, NULL);

}
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
		count++;
		printf("Count : %d\n", count);
		if (count == 5)
		{
				old.sa_handler = new_function;
				sigaction(SIGINT, &old, NULL);
		}
}
int main()
{
		new.sa_handler = my_function;
		sigaction(SIGINT, &new, &old);
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
int count;
struct sigaction new, old;
void my_function(int signum, siginfo_t *s, void *ptr)
{
		printf("Got Signal : %d\n", signum);
		printf("Pid : %d\n", s->si_pid);
}
int main()
{
		new.sa_flags = SA_SIGINFO;
		new.sa_sigaction = my_function;
		sigaction(SIGINT, &new, &old);
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
int main()
{
		signal(SIGCHLD, my_function);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						sleep(2);
						printf("CHILD exiting\n");
						exit(0);

				default :
						printf("PARENT Process\n");
						sleep(5);
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
int main()
{
		signal(SIGCHLD, my_function);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						sleep(2);
						printf("CHILD exiting\n");
						exit(0);

				default :
						printf("PARENT Process\n");
						//while (1);
						pause();
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
int main()
{
		signal(SIGCHLD, my_function);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						printf("%d\n", getpid());
						sleep(20);
						printf("CHILD exiting\n");
						exit(0);

				default :
						printf("PARENT Process\n");
						while (1);
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
void my_child(int sig)
{
		printf("Got Signal from Parent : %d\n", sig);
		printf("In Child Handler\n");
}
int main()
{
		signal(SIGCHLD, my_function);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						signal(SIGUSR1, my_child);
						printf("CHILD Process\n");
						printf("%d\n", getpid());
						sleep(20);
						printf("CHILD exiting\n");
						exit(0);

				default :
						printf("PARENT Process\n");
						//sleep(5);
						//kill(pid, SIGUSR1);
						pause();
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		int status, pid;
		pid =  wait(&status);
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
		printf("Pid : %d\n", pid);
		printf("Exit status : %d\n", WEXITSTATUS(status));
}
int main()
{
		signal(SIGCHLD, my_function);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						printf("%d\n", getpid());
						sleep(5);
						printf("CHILD exiting\n");
						exit(5);

				default :
						printf("PARENT Process\n");
						while (1);
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
int main()
{
		signal(SIGCHLD, my_function);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						printf("%d\n", getpid());
						sleep(5);
						printf("CHILD exiting\n");
						exit(5);

				default :
						printf("PARENT Process\n");
						while (1);
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
struct sigaction new;
void my_function(int signum, siginfo_t *p, void *ptr)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
int main()
{
		new.sa_flags = SA_NOCLDSTOP;
		new.sa_sigaction = &my_function;
		sigaction(SIGCHLD, &new, NULL);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						printf("%d\n", getpid());
						sleep(20);
						printf("CHILD exiting\n");
						exit(5);

				default :
						printf("PARENT Process\n");
						while (1);
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
struct sigaction new;
void my_function(int signum, siginfo_t *p, void *ptr)
{
		printf("Got Signal : %d\n", signum);
		printf("Child Terminated\n");
}
int main()
{
		new.sa_flags = SA_NOCLDWAIT;
		new.sa_flags = SA_SIGINFO;
		new.sa_sigaction = &my_function;
		sigaction(SIGCHLD, &new, NULL);
		int pid = fork();
		switch (pid)
		{
				case -1:
						printf("fork() FAILURE\n");
						break;

				case 0:
						printf("CHILD Process\n");
						printf("%d\n", getpid());
						sleep(20);
						printf("CHILD exiting\n");
						exit(5);

				default :
						printf("PARENT Process\n");
						printf("P : %d\n", getpid());
						while (1);
						//pause();
						printf("PARENT exiting\n");
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
		alarm(2);
}
int main()
{
		signal(SIGALRM, my_function);
		alarm(5);
		printf("PID : %d\n", getpid());
		while (1)
		{
				printf("Hello\n");
				sleep(1);
		}
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
}
int main()
{
		signal(SIGALRM, my_function);
		printf("PID : %d\n", getpid());
		printf("Hello\n");
		sleep(2);
		raise(SIGALRM);
		sleep(2);
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
}
int main()
{
		signal(SIGUSR1, my_function);
		printf("PID : %d\n", getpid());
		printf("Hello\n");
		sleep(2);
		raise(SIGUSR1);
		sleep(2);
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
		alarm(3);
}
int main()
{
		signal(SIGALRM, my_function);
		alarm(5);
		printf("PID : %d\n", getpid());
		pause();
		return 0;
}
#endif

#if 1
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
}
int main()
{
		signal(SIGKILL, my_function);
		alarm(5);
		printf("PID : %d\n", getpid());
		sleep(3);
		kill(getpid(), SIGKILL);
		return 0;
}
#endif

#if 0
void my_function(int signum)
{
		printf("Got Signal : %d\n", signum);
		printf("I came to my own function\n");
}
int main()
{
		signal(SIGALRM, my_function);
		alarm(5);
		printf("PID : %d\n", getpid());
		int rem = sleep(10);
		printf("Rem : %d\n", rem);
		sleep(rem);
		printf("main terminated\n");
		return 0;
}
#endif

#if 0
struct sigaction new;
void my_function(int signum, siginfo_t *p, void *ptr)
{
		printf("Got Signal : %d\n", signum);
}
int main()
{
		new.sa_flags = SA_SIGINFO;
		//new.sa_flags = SA_RESTART;
		new.sa_sigaction = &my_function;
		sigaction(SIGINT, &new, NULL);
		char ch;
		int ret;
		ret = read(0, &ch, 1);
		if (ret == -1)
		{
				if (errno == EINTR)
						perror("Error : ");
		}
		printf("Ch : %c\n", ch);
		return 0;
}
#endif





































