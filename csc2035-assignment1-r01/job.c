/*
 * Replace the following string of 0s with your student number
 * c4051447
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "job.h"

/*
 * DO NOT EDIT the job_new function.
 */
job_t* job_new(pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {
    return job_set((job_t*) malloc(sizeof(job_t)), pid, id, priority, label);
}

/*
 * TODO: you must implement this function
 */
job_t* job_copy(job_t* src, job_t* dst) {

    if (src == NULL)
        return NULL;


    if (strlen(src->label) != MAX_NAME_SIZE - 1)
        return NULL;


    if (src == dst)
        return dst;


    if (dst == NULL) {
        dst = malloc(sizeof(job_t));
        if (!dst)
            return NULL;
    }


    dst->pid = src->pid;
    dst->id = src->id;
    dst->priority = src->priority;


    memcpy(dst->label, src->label, MAX_NAME_SIZE);
    dst->label[MAX_NAME_SIZE - 1] = '\0';

    return dst;
}

/*
 * TODO: you must implement this function
 */
void job_init(job_t* job) {

    if (job == NULL)
        return;

	memset(job, PAD_STRING[0], sizeof(job_t));
	job->label[MAX_NAME_SIZE - 1] = '\0';


/*
 * TODO: you must implement this function
 */
bool job_is_equal(job_t* j1, job_t* j2) {

    if (j1 == j2) return true;
	if (!j1 || !j2) return false;

	return j1->pid == j2->pid &&
       j1->id == j2->id &&
       j1->priority == j2->priority &&
       strcmp(j1->label, j2->label) == 0;

}

/*
 * TODO: you must implement this function.
 * Hint:
 * - read the information in job.h about padding and truncation of job
 *      labels
 */
job_t* job_set(job_t* job, pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {

    if (job == NULL)
        return NULL;

    job->pid = pid;
    job->id = id;
    job->priority = priority;


    if (label == NULL || label[0] == '\0') {
        memset(job->label, PAD_STRING[0], MAX_NAME_SIZE - 1);
        job->label[MAX_NAME_SIZE - 1] = '\0';
        return job;
    }

    size_t len = strlen(label);
    if (len > MAX_NAME_SIZE - 1)
        len = MAX_NAME_SIZE - 1;

    memcpy(job->label, label, len);

    for (size_t i = len; i < MAX_NAME_SIZE - 1; i++)
        job->label[i] = PAD_STRING[0];

    job->label[MAX_NAME_SIZE - 1] = '\0';

    return job;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see malloc and calloc system library functions for dynamic allocation,
 *      and the documentation in job.h for when to do dynamic allocation
 */
char* job_to_str(job_t* job, char* str) {

    if (job == NULL)
        return NULL;

    if (strlen(job->label) != MAX_NAME_SIZE - 1)
        return NULL;

    if (str == NULL) {
        str = malloc(JOB_STR_SIZE);
        if (!str)
            return NULL;
    }

    snprintf(str, JOB_STR_SIZE, JOB_STR_FMT,
             job->pid, job->id, job->priority, job->label);

    return str;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see the hint for job_to_str
 */
job_t* str_to_job(char* str, job_t* job) {

    if (str == NULL)
        return NULL;

    if (strlen(str) != JOB_STR_SIZE - 1)
        return NULL;

    if (job == NULL) {
        job = malloc(sizeof(job_t));
        if (!job)
            return NULL;
    }

    pid_t pid;
    unsigned int id;
    unsigned int pri;
    char labelbuf[MAX_NAME_SIZE];

    int n = sscanf(str, JOB_STR_FMT, &pid, &id, &pri, labelbuf);

    if (n != 4)
        return NULL;

    if (strlen(labelbuf) != MAX_NAME_SIZE - 1)
        return NULL;

    return job_set(job, pid, id, pri, labelbuf);
}

/*
 * TODO: you must implement this function
 * Hint:
 * - look at the allocation of a job in job_new
 */
void job_delete(job_t* job) {

    if (job == NULL)
        return;

    free(job);
}


