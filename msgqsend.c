
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define PERMS 0644
#define NUM_INTS 50
#define TYPE_DATA 1
#define TYPE_END  2   /* mtype 2 = slut på överföringen */

struct my_msgbuf {
   long mtype;
   int  mvalue;       /* ett heltal i stället för char mtext[200] */
};

int main(void) {
   struct my_msgbuf buf;
   int msqid;
   int i;
   key_t key;
   system("touch msgq.txt");

   if ((key = ftok("msgq.txt", 'B')) == -1) {
      perror("ftok");
      exit(1);
   }

   if ((msqid = msgget(key, PERMS | IPC_CREAT)) == -1) {
      perror("msgget");
      exit(1);
   }
   printf("message queue: ready to send messages.\n");

   srand(time(NULL));
   buf.mtype = TYPE_DATA;

   for (i = 0; i < NUM_INTS; i++) {
      buf.mvalue = 1 + rand() % (INT_MAX - 1);   /* 0 < x < INT_MAX */

      /* storleken är sizeof(int); mtype räknas inte med */
      if (msgsnd(msqid, &buf, sizeof(int), 0) == -1) {
         perror("msgsnd");
         exit(1);
      }
      printf("sent [%d]: %d\n", i + 1, buf.mvalue);
   }

   /* slutmarkör: ett meddelande med annan mtype */
   buf.mtype = TYPE_END;
   buf.mvalue = 0;
   if (msgsnd(msqid, &buf, sizeof(int), 0) == -1) {
      perror("msgsnd");
      exit(1);
   }

   /* OBS: kön tas inte bort här, det gör mottagaren när allt är läst */
   printf("message queue: done sending messages.\n");
   return 0;
}


//#include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <errno.h>
// #include <sys/types.h>
// #include <sys/ipc.h>
// #include <sys/msg.h>

// #define PERMS 0644
// struct my_msgbuf {
//    long mtype;
//    char mtext[200];
// };

// int main(void) {
//    struct my_msgbuf buf;
//    int msqid;
//    int len;
//    key_t key;
//    system("touch msgq.txt");

//    if ((key = ftok("msgq.txt", 'B')) == -1) {
//       perror("ftok");
//       exit(1);
//    }

//    if ((msqid = msgget(key, PERMS | IPC_CREAT)) == -1) {
//       perror("msgget");
//       exit(1);
//    }
//    printf("message queue: ready to send messages.\n");
//    printf("Enter lines of text, ^D to quit:\n");
//    buf.mtype = 1; /* we don't really care in this case */

//    while(fgets(buf.mtext, sizeof buf.mtext, stdin) != NULL) {
//       len = strlen(buf.mtext);
//       /* remove newline at end, if it exists */
//       if (buf.mtext[len-1] == '\n') buf.mtext[len-1] = '\0';
//       if (msgsnd(msqid, &buf, len+1, 0) == -1) /* +1 for '\0' */
//          perror("msgsnd");
//    }
//    strcpy(buf.mtext, "end");
//    len = strlen(buf.mtext);
//    if (msgsnd(msqid, &buf, len+1, 0) == -1) /* +1 for '\0' */
//       perror("msgsnd");

//    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
//       perror("msgctl");
//       exit(1);
//    }
//    printf("message queue: done sending messages.\n");
//    return 0;
// }
