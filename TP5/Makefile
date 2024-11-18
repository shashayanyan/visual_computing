#######################################
# Makefile PBM                        #
#                                     #
# E.B.                                #
#######################################


PROG = segmentation 


all : $(PROG) 

OBJS = segmentation.o Util.o
# Variables for file compilation
CC        =  gcc
CFLAGS    =  -g -Wall
CPPFLAGS  =  -DDEBUG
LDFLAGS   =  -lm

#segmentation : segmentation.o Util.o

$(PROG) : $(OBJS)
	$(CC)  $(CFLAGS) $(CPPFLAGS) -o $(PROG) $(OBJS) $(LDFLAGS)

%.o : %.c
	$(CC) $(CFLAGS) $(CPPFLAGS)  -c $< -o $@ $(LDFLAGS)

clean :
	@rm -f *.o

cleanall : clean
	@rm -f $(PROG) 