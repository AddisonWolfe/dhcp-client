#include <stdio.h>
#include <arpa/inet.h>
#include <string.h>
#include "dhcp.h"
#include "format.h"

void
dump_msg (msg_t *msg, size_t size)
{

  printf ("------------------------------------------------------\n");
  printf ("BOOTP Options\n");
  printf ("------------------------------------------------------\n");
  
  //op
  if(msg->op == 1){
    printf("Op Code (op) = %d [BOOTREQUEST]\n", msg->op);
  }
  else if(msg->op ==2){
    printf("Op Code (op) = %d [BOOTREPLY]\n", msg->op);
  }

  //htype
  if(msg->htype == 1){
    printf("Hardware Type (htype) = %d [Ethernet (10Mb)]\n", msg->htype);
  }
  else if(msg->htype ==6){
    printf("Hardware Type (htype) = %d [IEEE 802 Networks]\n", msg->htype);
  }
  else if(msg->htype ==7){
    printf("Hardware Type (htype) = %d [ARCNET]\n", msg->htype);
  }
  else if(msg->htype ==15){
    printf("Hardware Type (htype) = %d [Frame Relay]\n", msg->htype);
  }
  else if(msg->htype ==18){
    printf("Hardware Type (htype) = %d [Fibre Channel]\n", msg->htype);
  }

  //hlen
  printf("Hardware Address Length (hlen) = %d\n", msg->hlen);
  
  //hops
  printf("Hops (hops) = %d\n", msg->hops);

  //xid
  //correct the byte order
  msg->xid = ((msg->xid >> 24) & 0x000000FF) |
           ((msg->xid >> 8) & 0x0000FF00) |
           ((msg->xid << 8) & 0x00FF0000) |
           ((msg->xid << 24) & 0xFF000000);
  printf("Transaction ID (xid) = %d (0x%02x)\n", msg->xid, msg->xid);

  //secs
  //correct the byte order
  msg->secs = (msg->secs >> 8) | (msg->secs << 8);

  //get time conversions
  int days = msg->secs / (24 * 3600);
  int hours = (msg->secs % (24 * 3600)) / 3600;
  int minutes = (msg->secs % 3600) / 60;
  int seconds = msg->secs % 60;
  printf("Seconds (secs) = %d Days, %d:%02d:%02d\n",days, hours, minutes, seconds);


  //flags
  printf("Flags (flags) = %d\n", msg->flags);

  //ciaddr
  printf("Client IP Address (ciaddr) = %s\n", inet_ntoa(msg->ciaddr));

  //yiaddr
  printf("Your IP Address (yiaddr) = %s\n", inet_ntoa(msg->yiaddr));  

  //siaddr
  printf("Server IP Address (siaddr) = %s\n", inet_ntoa(msg->siaddr));  

  //giaddr
  printf("Relay IP Address (giaddr) = %s\n", inet_ntoa(msg->giaddr));  

  //chaddr
  printf("Client Ethernet Address (chaddr) = ");
  for(int i=0; i<msg->hlen; i++)
  {
    printf("%02x", msg->chaddr[i]);
  }
  printf("\n");

  //dhcp
  if(size > sizeof(msg_t))
  {
    uint32_t magicNum = *(uint32_t *)((uint8_t *)msg + 236);

    //flip byte ordering
    magicNum = ((magicNum >> 24) & 0x000000FF) |
    ((magicNum >> 8) & 0x0000FF00) |
    ((magicNum << 8) & 0x00FF0000) |
    ((magicNum  << 24) & 0xFF000000);
    if(magicNum== MAGIC_COOKIE)
    {
        printf ("------------------------------------------------------\n");
        printf ("DHCP Options\n");
        printf ("------------------------------------------------------\n");
        printf ("Magic Cookie = [OK]\n");
    }

    uint8_t type = *((uint8_t *)msg + 242);
    char *types[] = {"Discover", "Offer", "Request", "Decline", "ACK", "NAK", "Release"};

    //print type
    if(type){
      printf("Message Type = DHCP %s\n", types[type-1]);
    }

    int optionArea = size -242;
  
    //Offer, ACK
    if(type ==2 || type ==5)
    {
      findLeaseTime(msg, optionArea);
      findServerIdentifier(msg, optionArea);
    }

    //Request, Decline
    if(type ==3 || type == 4)
    {
      findRequest(msg, optionArea);
      findServerIdentifier(msg, optionArea);
    }

    //Release, NAK
    if(type == 6 || type ==7)
    {
      findServerIdentifier(msg,optionArea);
    }

  }

}

void
findLeaseTime(msg_t *msg, int optionArea)
{
  //lease time
  //find the first occurence of the option 51
  //only searches area after the type code
  void *occur = memchr((uint8_t *)msg + 236, 51, optionArea);

  //obtain the time by increasing to occurence by 2, accounting for the code and len
  uint32_t time = *(uint32_t *)((uint8_t *)occur + 2);
  //reorder the bits
  time = ntohl(time);

  //get time conversions
  int days = time / (24 * 3600);
  int hours = (time % (24 * 3600)) / 3600;
  int mins = (time % 3600) / 60;
  int secs = time % 60;
  printf("IP Address Lease Time = %d Days, %d:%02d:%02d\n",days, hours, mins, secs);

}

void
findServerIdentifier(msg_t *msg, int optionArea)
{
    //Server identifier
    void *occur = memchr((uint8_t *)msg + 236, 54, optionArea);
    struct in_addr serv = *(struct in_addr *)((uint8_t *)occur + 2);
    printf("Server Identifier = %s\n", inet_ntoa(serv));
}

void 
findRequest(msg_t *msg, int optionArea)
{
    //Request
    void *occur = memchr((uint8_t *)msg + 236, 50, optionArea);
    struct in_addr req = *(struct in_addr *)((uint8_t *)occur + 2);
    printf("Request = %s\n", inet_ntoa(req));
}

