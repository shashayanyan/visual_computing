#######################################
# Makefile PBM                        #
#                                     #
# E.B.                                #
#######################################


PROG = edge_detection 


all : $(PROG) 

OBJS = edge_detection.o Util.o
# Variables for file compilation
CC        =  gcc
CFLAGS    =  -g -Wall
CPPFLAGS  =  -DDEBUG
LDFLAGS   =  -lm

#edge_detection : edge_detection.o Util.o

$(PROG) : $(OBJS)
	$(CC)  $(CFLAGS) $(CPPFLAGS) -o $(PROG) $(OBJS) $(LDFLAGS)

%.o : %.c
	$(CC) $(CFLAGS) $(CPPFLAGS)  -c $< -o $@ $(LDFLAGS)

clean :
	@rm -f *.o

cleanall : clean
	@rm -f $(PROG) 