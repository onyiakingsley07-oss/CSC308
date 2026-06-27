#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>

#define SHM_SIZE 1024
#define SEM_NAME "/shared_mem_sync_123"

int main() {
    int shmid;
    char *shmaddr;
    pid_t pid;
    sem_t *sem;

    // 1. Create a shared memory segment
    shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget failed");
        exit(1);
    }

    // 2. Attach the shared memory segment
    shmaddr = (char *)shmat(shmid, NULL, 0);
    if (shmaddr == (char *)-1) {
        perror("shmat failed");
        exit(1);
    }

    // 3. Initialize a named semaphore for synchronization (starts at 0)
    // We use a named semaphore here because it's best practice for cross-process sync
    sem_unlink(SEM_NAME); // Clear any old semaphore with this name just in case
    sem = sem_open(SEM_NAME, O_CREAT, 0666, 0);

    pid = fork(); // Fork the process

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        // --- CHILD PROCESS (Reader) ---
        printf("[Child] Waiting for parent to write data...\n");
        
        sem_wait(sem); // Wait for the parent to signal that data is ready
        
        printf("[Child] Read from shared memory: '%s'\n", shmaddr);

        // Detach shared memory from child
        shmdt(shmaddr); 
        exit(0);
    } else {
        // --- PARENT PROCESS (Writer) ---
        sleep(1); // Ensure child hits sem_wait first to demonstrate the wait
        
        // Write to shared memory
        strncpy(shmaddr, "Hello from the Parent Process via Shared Memory!", SHM_SIZE);
        printf("[Parent] Wrote data to shared memory.\n");
        
        sem_post(sem); // Signal the child that data is ready

        wait(NULL); // Wait for child process to terminate completely

        // 4. Clean up
        shmdt(shmaddr);                  // Detach memory from parent
        shmctl(shmid, IPC_RMID, NULL);   // Mark memory segment to be destroyed
        
        sem_close(sem);                  // Close semaphore
        sem_unlink(SEM_NAME);            // Unlink/remove named semaphore
        
        printf("[Parent] Cleaned up shared memory and semaphores.\n");
    }

    return 0;
}