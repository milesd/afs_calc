/*
# Dan Hamel
# Feb. 06 92
#
# This program is intended as a tool to be used  with cmdebug or kdump
# to calculate the vnode number based on the inode number (it's the
# complement of the calcinode program). 
#
# The actual inode you'll see via ls -lia is a combo of the least
# significant 15 bits of the vol id, and the least significant
# 16 bits of the vnode. Therefore, this program cannot calculate
# the volume number accurately beacuase we can't reliably recover 
# those truncated bits. However, we can take a guess that the base
# (sig 16 bits) is the same as that of root.afs. If a cell assigns vol 
# id's, or has a huge number of volumes, the answer will be bogus...but 
# we give the warning.  It will also give bad results if the vnode
# number was > 2**16.
#
# The fid is volume number and the vnode number. Example:
#             fid(c=1, v=1969552204, n=176, u=417)
#                      ^^^^^^^^^^^^  ^^^^^
*/

#include <stdio.h>

int vnode, firstvol, vol, inode;

main() {

printf("\nEnter inode number: ");
scanf("%d", &inode);

firstvol = 536870912;     /* first vol id used in a cell */
firstvol &= 0xFFFF0000;   /* most sig 16 bits of 'base' volume */
vol = inode & 0xFFFF0000;
vol = vol >> 16;
vol = firstvol | vol;     /* assume same 'base' */

vnode = inode & 0x0000FFFF;  /* kill most sig 16 bits */
printf("fid: v=%d, n=%d\n\n", vol, vnode);

printf("Volume number may be wrong for cells with large no. of volumes.\n");
printf("To verify volume number, 'fs lq <dir>' and 'vos listvldb <vol>'\n\n");


}

   

