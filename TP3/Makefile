#######################################
# Makefile PBM                        #
#                                     #
# E.B.                                #
#######################################


PROG = filter_application 


all : $(PROG) 

OBJS = filter_application.o Util.o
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