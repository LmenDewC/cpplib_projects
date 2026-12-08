#ifndef FCNTL_H
#define FCNTL_H

// FILE ACCESS MODES
#define O_RDONLY        00000000
#define O_WRONLY        00000001
#define O_RDWR          00000002
#define O_ACCMODE       00000003

// FILE CREATION FLAGS
#define O_CREAT         00000100
#define O_EXCL          00000200
#define O_NOCTTY        00000400
#define O_TRUNC         00001000

// FILE STATUS FLAGS
#define O_APPEND        00002000
#define O_NONBLOCK      00004000
#define O_DSYNC         00010000
#define O_ASYNC         00020000
#define O_DIRECT        00040000
#define O_LARGEFILE     00100000
#define O_DIRECTORY     00200000
#define O_NOFOLLOW      00400000
#define O_NOATIME       01000000
#define O_CLOEXEC       02000000
#define O_SYNC          04010000
#define O_PATH          010000000
#define O_TMPFILE       020200000

// FD FLAGS
#define FD_CLOEXEC      00000001

// FCNTL COMMANDS
#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#define F_GETLK         5
#define F_SETLK         6
#define F_SETLKW        7
#define F_SETOWN        8
#define F_GETOWN        9
#define F_SETSIG        10
#define F_GETSIG        11
#define F_SETOWN_EX     15
#define F_GETOWN_EX     16
#define F_GETOWNER_UIDS 17

// OPEN FILE DESCRIPTION LOCKING
#define F_OFD_GETLK     36
#define F_OFD_SETLK     37
#define F_OFD_SETLKW    38

// LOCK TYPES
#define F_RDLCK         0
#define F_WRLCK         1
#define F_UNLCK         2

// BSD LOCKING
#define LOCK_SH         1
#define LOCK_EX         2
#define LOCK_NB         4
#define LOCK_UN         8
#define LOCK_MAND       32
#define LOCK_READ       64
#define LOCK_WRITE      128
#define LOCK_RW         192

// FILE OWNER TYPES
#define F_OWNER_TID     0
#define F_OWNER_PID     1
#define F_OWNER_PGRP    2

// OTHER FLAGS
#define F_LINUX_SPECIFIC_BASE 1024
#define F_EXLCK         4
#define F_SHLCK         8

#endif