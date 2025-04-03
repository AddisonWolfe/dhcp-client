#ifndef __cs361_format__
#define __cs361_format__

// Print the DHCP message to the specified output file stream
void dump_msg (msg_t *, size_t);

//Find and print the IP Address lease time
void findLeaseTime(msg_t *, int);

//Find and print the Server Identifier
void
findServerIdentifier(msg_t *, int);

//Find and print Request
void findRequest(msg_t *msg, int optionArea);
#endif
