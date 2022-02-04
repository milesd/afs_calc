/*
# Dan Hamel
# Feb 6, 1992 
#
# This program is intended as a tool to be used  with cmdebug, which
# gives info on cached files, etc. in the format:
#
# ** Cache entry @ 0xff141968 for 1.1969536637.3.203
#                                   ^^^^^^^^^^ ^
#                      where:       vol_id     vnode
#
# or with kdump which lists fids as follows:
#
#        fid(c=c037cf05, v=536870931, n=40, u=5205)
#                          ^^^^^^^^^    ^^
# The actual inode you'll see via ls -lia is a combo of the least
# significant 15 bits of the vol id, and the least significant
# 16 bits of the vnode.
#
*/

#include <stdio.h>

int vol, vnode, inode;

main() {

printf("\nEnter volume id: ");
scanf("%d", &vol);
printf("Enter vnode no.: ");
scanf("%d", &vnode);

vol &= 0x7FFF;           /* keep least sig 15 bytes */
vol = vol << 16;         /* make least sig 16 the most sig 16 bytes */
vnode &= 0xFFFF;         /* keep least sig 16 bytes */
inode = vol | vnode;     /* combine from vol and vnode */
printf("Inode number: %d\n\n", inode);
}

   

