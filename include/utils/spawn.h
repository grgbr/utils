/******************************************************************************
 * SPDX-License-Identifier: LGPL-3.0-only
 *
 * This file is part of Utils.
 * Copyright (C) 2017-2026 Grégor Boirie <gregor.boirie@free.fr>
 ******************************************************************************/

/**
 * @file
 * Spawn interface
 *
 * @author    Grégor Boirie <gregor.boirie@free.fr>
 * @date      09 Feb 2026
 * @copyright Copyright (C) 2017-2026 Grégor Boirie.
 * @license   [GNU Lesser General Public License (LGPL) v3]
 *            (https://www.gnu.org/licenses/lgpl+gpl-3.0.txt)
 */

#ifndef _ETUX_SPAWN_H
#define _ETUX_SPAWN_H

#include <utils/cdefs.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#if defined(CONFIG_UTILS_ASSERT_API)
#include <utils/path.h>
#endif /* defined(CONFIG_UTILS_ASSERT_API) */

#if defined(CONFIG_UTILS_ASSERT_API)

#include <stroll/assert.h>

#define etux_spawn_assert_api(_expr) \
	stroll_assert("utils:spawn", _expr)

#else  /* !defined(CONFIG_UTILS_ASSERT_API) */

#define etux_spawn_assert_api(_expr)

#endif /* defined(CONFIG_UTILS_ASSERT_API) */

#if defined(CONFIG_UTILS_ASSERT_INTERN)

#define etux_spawn_assert_intern(_expr) \
	stroll_assert("utils:spawn", _expr)

#else  /* !defined(CONFIG_UTILS_ASSERT_API) */

#define etux_spawn_assert_intern(_expr)

#endif /* defined(CONFIG_UTILS_ASSERT_INTERN) */

static inline __utils_nothrow __warn_result
pid_t
etux_spawn_fork(void)
{
	pid_t pid;

	pid = fork();
	if (pid >= 0)
		/* Parent or child... */
		return pid;

	/* Error... */
	etux_spawn_assert_intern(errno != ENOSYS);

	return -errno;
}

static inline __utils_nothrow __warn_result
pid_t
etux_spawn_vfork(void)
{
	pid_t pid;

	pid = vfork();
	if (pid >= 0)
		/* Parent or child... */
		return pid;

	/* Error... */
	etux_spawn_assert_intern(errno != ENOSYS);

	return -errno;
}

static inline __utils_nonull(1, 2) __utils_nothrow
int
etux_spawn_execve(const char * file, char * const argv[], char * const envp[])
{
	etux_spawn_assert_api(upath_validate_path_name(file) > 0);
	etux_spawn_assert_api(argv);
	etux_spawn_assert_api(argv[0]);
	etux_spawn_assert_api(!envp || envp[0]);

	execve(file, argv, envp);

	/* execve(2) never returns in case of success... */
	etux_spawn_assert_intern(errno != EFAULT);
	etux_spawn_assert_intern(errno != ENAMETOOLONG);

	return -errno;
}

static inline __utils_nonull(1, 2) __utils_nothrow
int
etux_spawn_execvpe(const char * file, char * const argv[], char * const envp[])
{
	etux_spawn_assert_api(upath_validate_path_name(file) > 0);
	etux_spawn_assert_api(argv);
	etux_spawn_assert_api(argv[0]);
	etux_spawn_assert_api(!envp || envp[0]);

	execvpe(file, argv, envp);

	/* execve(2) never returns in case of success... */
	etux_spawn_assert_intern(errno != EFAULT);
	etux_spawn_assert_intern(errno != ENAMETOOLONG);

	return -errno;
}

/*
 * See waitid(2) and siginfo_t(3)
 */
static inline __utils_nonull(3)
int
etux_spawn_waitid(idtype_t type, id_t id, siginfo_t * info, int options)
{
#define ETUX_SPAWN_WAITID_VALID_FLAGS \
	(WEXITED | WSTOPPED | WCONTINUED | \
	 WNOHANG | WNOWAIT | \
	 __WCLONE | __WALL | __WNOTHREAD)
	etux_spawn_assert_api((type == P_PID) ||
#if defined(P_PIDFD)
	                      (type == P_PIDFD) ||
#endif /* defined(P_PIDFD) */
	                      (type == P_PGID) ||
	                      (type == P_ALL));
	etux_spawn_assert_api((type != P_PID) || (id > 0));
	etux_spawn_assert_api(info);
	etux_spawn_assert_api(!((unsigned int)options &
	                        ~ETUX_SPAWN_WAITID_VALID_FLAGS));

	if (!waitid(type, id, info, options))
		return 0;

#if defined(P_PIDFD)
	etux_spawn_assert_intern((type == P_PIDFD) || (errno != EAGAIN));
#endif /* defined(P_PIDFD) */
	etux_spawn_assert_intern(!(options & WNOHANG) || (errno != EINTR));
	etux_spawn_assert_api(errno != EINVAL);

	return -errno;
}

extern __utils_nonull(1, 2)
FILE *
etux_spawn_popen(const char * path,
		 char * const argv[],
		 char * const envp[],
		 int          flags);

extern __utils_nonull(1)
int
etux_spawn_pclose(FILE * stream);

extern __utils_nonull(1, 2)
int
etux_spawn_system(const char * path,
		  char * const argv[],
		  char * const envp[]);

#endif /* _ETUX_SPAWN_H */
