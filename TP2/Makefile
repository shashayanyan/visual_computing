#######################################
# Makefile PBM                        #
#                                     #
# E.B.                                #
#######################################


PROG = imageFormation 


all : $(PROG) 

OBJS = imageFormation.o imageFormationUtils.o Util.o
# Variables for file compilation
CC        =  gcc
CFLAGS    =  -g -Wall
CPPFLAGS  =  -DDEBUG
LDFLAGS   =  -lm

#imageFormation : imageFormation.o Util.o

$(PROG) : $(OBJS)
	$(CC)  $(CFLAGS) $(CPPFLAGS) -o $(PROG) $(OBJS) $(LDFLAGS)

%.o : %.c
	$(CC) $(CFLAGS) $(CPPFLAGS)  -c $< -o $@ $(LDFLAGS)

clean :
	@rm -f *.o

cleanall : clean
	@rm -f $(PROG) 

