/*
    Copyright © 2026 Michal Schulz <michal.schulz@gmx.de>
    https://github.com/michalsc

    This Source Code Form is subject to the terms of the
    Mozilla Public License, v. 2.0. If a copy of the MPL was not distributed
    with this file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#ifndef _CONFIG_H
#define _CONFIG_H

#define HAVE_FPU            1
#define HAVE_ALTIVEC        0
#define HAVE_SEGMENTS       0
#define HAVE_BAT            0

#define STARTUP_DOORBELL    0xffefff80
#define GLOBAL_PPCBASE      0xffeffffc

#endif /* _CONFIG_H */
