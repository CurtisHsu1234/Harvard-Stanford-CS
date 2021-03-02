#include "sh61.hh"
#include <cstring>
#include <cerrno>
#include <vector>
#include <sys/stat.h>
#include <sys/wait.h>
#include "helpers.cc"
#include <queue>
#include <set>
#include <map>
using namespace std;

#include <unistd.h>

set<pid_t> not_done;


// struct command
//    Data structure describing a command. Add your own stuff.

struct command {
    std::vector<std::string> args;
    pid_t pid;      // process ID running this command, -1 if none

    command();
    ~command();

    //bool special_token = false;
    vector<vector<string>> all;
    vector<pid_t> pi_list;
    vector<int> op;

    // std::queue<std::vector<std::string>> que;
    // pid_t child_one;
    // pid_t child_two = 0;

    pid_t make_child(pid_t pgid);
    map<pid_t, string> token_one_type;
};

void signal_handler(int signal); 
// command::command()
//    This constructor function initializes a `command` structure. You may
//    add stuff to it as you grow the command structure.

command::command() {
    this->pid = -1;
}


// command::~command()
//    This destructor function is called to delete a command.

command::~command() {
}


// COMMAND EXECUTION

// command::make_child(pgid)
//    Create a single child process running the command in `this`.
//    Sets `this->pid` to the pid of the child process and returns `this->pid`.
//
//    PART 1: Fork a child process and run the command using `execvp`.
//       This will require creating an array of `char*` arguments using
//       `this->args[N].c_str()`.
//    PART 5: Set up a pipeline if appropriate. This may require creating a
//       new pipe (`pipe` system call), and/or replacing the child process's
//       standard input/output with parts of the pipe (`dup2` and `close`).
//       Draw pictures!
//    PART 7: Handle redirections.
//    PART 8: The child process should be in the process group `pgid`, or
//       its own process group (if `pgid == 0`). To avoid race conditions,
//       this will require TWO calls to `setpgid`.

void redirection(vector<vector<string>> all, vector<int> op, int g, map<pid_t, string> token_one_type) {
    std::vector<std::string> ag = all[g];                      

    const char *cmd = ag[0].c_str();       
    
    
    int f = 0;     
    int pass = 0;  

    if (g <= 1) {
        pass = 0;
    } else {
        pass = 1;
    }                                                                  
                            
    if (pass == 1) {
        if (op[g-2] == 1) {
            for (int i = g; i >= g-1; --i) {
                std::vector<std::string> ag = all[i];                      
                const char *cmd = ag[0].c_str();  

               
                if (token_one_type.find(i-1)->second == ">") {
                    f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);

                    if (f == -1) {
                        fprintf(stderr,"No such file or directory\n");
                        _exit(1);
                    } 
                 

                    dup2(f, 1);
                } else if (token_one_type.find(i-1)->second == "2>") {
                    f = open(cmd, O_CREAT|O_RDWR, 0666);

                    if (f == -1) {
                        fprintf(stderr,"No such file or directory\n");
                        _exit(1);
                    } 
                    

                    dup2(f, 2); 
                } else {
                    f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);

                    if (f == -1) {
                        fprintf(stderr,"No such file or directory\n");
                        _exit(1);
                    }                   

                    dup2(f, 0); 
                }
            }

            std::vector<std::string> ag = all[g-2];                      
            const char *cmd = ag[0].c_str();       
            const char* ar[ag.size()+1];
            for (int i = 0; i < ag.size(); ++i) {
                ar[i] = ag[i].c_str();
            }
            ar[ag.size()] = nullptr;
            int r = execvp(cmd, (char**) ar); 

            if (r == -1) {
                _exit(1);
            }

            _exit(1);
        }
    }


    if (pass == 0 || pass == 1) {
        if (token_one_type.find(g-1)->second == ">") {
            f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);

            if (f == -1) {
                fprintf(stderr,"No such file or directory\n");
                _exit(1);
            } 
        

            dup2(f, 1);

        } else if (token_one_type.find(g-1)->second == "2>") {
            f = open(cmd, O_CREAT|O_RDWR, 0666);

            if (f == -1) {
                fprintf(stderr,"No such file or directory\n");
                _exit(1);
            } 
            

            dup2(f, 2); 
        } else {
            f = open(cmd, O_RDWR, S_IRWXU);

            if (f == -1) {
                fprintf(stderr,"No such file or directory\n");
                _exit(1);
            } 
       

            dup2(f, 0); 
        }
    } 


    if (f >= 0) {
        std::vector<std::string> ag = all[g-1];                      
        const char *cmd = ag[0].c_str();       
        const char* ar[ag.size()+1];
        for (int i = 0; i < ag.size(); ++i) {
            ar[i] = ag[i].c_str();
        }
        ar[ag.size()] = nullptr;
        int r = execvp(cmd, (char**) ar); 

        if (r == -1) {
            _exit(1);
        }
    }
                                

    _exit(1);  
}

pid_t command::make_child(pid_t pgid) {
    //assert(this->args.size() > 0);
    assert(this->all.size() > 0);
    (void) pgid; // You won’t need `pgid` until part 8.
    // Your code here!

    this->pid = getpid();

    pid_t n;
    int u = 0;
    int zz = 0;
    for (int i = 0; i < this->all.size(); ++i) {

        if (u == 0) {
            n = fork();
        }

        std::vector<std::string> ag = this->all[i];                      
        const char *cmd = ag[0].c_str();       

        if (ag[0] == "cd") {              
            const char* ar[ag.size()+1];
            for (int i = 0; i < ag.size(); ++i) {
                ar[i] = ag[i].c_str();
            }
            ar[ag.size()] = nullptr;

            int number = chdir(ar[1]);         
        }

        if (i > 0) {
            ag = this->all[i-1];                      
            cmd = ag[0].c_str();       

            if (ag[0] == "cd" && this->op[i-1] == 5) { 
                std::vector<std::string> ag = this->all[i];                      
                const char *cmd = ag[0].c_str();  

                if (ag[0] == "pwd") {            
                    const char* ar[ag.size()+1];
                    for (int i = 0; i < ag.size(); ++i) {
                        ar[i] = ag[i].c_str();
                    }
                    ar[ag.size()] = nullptr;

                    int n = fork();

                    if (n == 0) {
                        int r = execvp(cmd, (char**) ar); 

                        if (r == -1) {                                
                            _exit(1);
                        }
                    }
                }

            }
        }

        if (n == 0) {  
            int r = set_signal_handler(SIGINT, signal_handler);
            setpgid(getpid(), 1);
            claim_foreground(1);
            fprintf(stdout, "pid: %i\n", getpid());



            int g = i;
            bool state;
            int initial = 0;
            do {

              
                std::vector<std::string> ag = this->all[i];                      
                const char *cmd = ag[0].c_str();       

                if (ag[0] == "cd") {    
                                                                                                                
                    _exit(1);
                }


                if (this->op[g] == 1 && this->op[g-1] != 4) {                    
                    _exit(1);
                } 

                if (g > 0) {
                    if (this->op[g-1] == 1 && this->op[g] == 4) {                        
                        _exit(1);
                    }
                }


                if (g > 0) {
                    if (this->op[g-1] == 1 && (this->op[g] != 5 && this->op[g] != 6 && this->op[g] != 4) && this->op[g-2] != 4) {
                        int b = fork();
                        
                        if (b == 0) {
                            redirection(this->all, this->op, g, this->token_one_type);                                  
                        }

                        _exit(1);
                    }
                }

                if (this->op[g-1] == 1 && this->op[g-2] == 4) {
                    _exit(1);
                }


                if (this->op[g] == 4) {
                    _exit(1);                 
                } 

                //fprintf(stdout, "8888888\n");    

                int statusus = 0;
                if (g != 0 && zz == 0) {
                    if (this->op[g] != 4 && this->op[g-1] == 4) {

                        if (this->op[g] == 1 && this->op[g+1] == 4) {
                            _exit(1);
                        }
                        

                        int i_two = g-1;
                        while (this->op[i_two] == 4) {
                            i_two -= 1;

                            if (i_two < 0) {
                                break;
                            }
                        }

                        if (i_two < 0) {
                            i_two = 0;
                        } else {
                            i_two += 1;
                        }

                        //if (i_two >= 2) {
                        if (i_two == -100) {
                            if ((this->op[i_two-1] == 5 || this->op[i_two-1] == 6) && this->op[i_two-2] == 4)  {
                                int n = fork();

                                if (n == 0) {
                                    std::vector<std::string> ag = this->all[i_two-1];                      

                                    const char *cmd = ag[0].c_str();       
                                    const char* ar[ag.size()+1];
                                    for (int i = 0; i < ag.size(); ++i) {
                                        ar[i] = ag[i].c_str();
                                    }
                                    ar[ag.size()] = nullptr;

                                    int r = execvp(cmd, (char**) ar); 

                                    if (r == -1) {                                
                                        _exit(1);
                                    }
                                }

                                int status_two;
                                pid_t exited_pid_two = waitpid(n, &status_two, 0);
                                assert(exited_pid_two == n);

                                if (status_two == 0) {
                                    if (this->op[i_two-1] == 6) {
                                        _exit(1);
                                        break;
                                    }                                    
                                } else {
                                    if (this->op[i_two-1] == 5) {
                                        _exit(1);
                                        break;
                                    } 
                                }
                            }
                        }

                   

                        int pipefd[2]; 
                        int pipefd_two[2];                       
                        int start = 0;

                        while (i_two != g) {

                            int number = 0;
                            if (start == 0) {
                                int r = pipe(pipefd);
                                assert(r == 0);
                                number = fork();                            
                            }
                       
                            if (number == 0 && start == 0) {
                                std::vector<std::string> ag = this->all[i_two];                      
                                const char *cmd = ag[0].c_str(); 


                                if (this->op[i_two-1] == 1) {
                                    // fprintf(stdout, "ssssssssssssssssss\n");
                                    // this->op[g-1] == 4
                                    //redirection(this->all, this->op, g, this->token_one_type); 
                                    int h = i_two;

                                    std::vector<std::string> ag = all[h];                      

                                    const char *cmd = ag[0].c_str();          
    
                                    int f = 0; 

                                    if (token_one_type.find(h-1)->second == ">") {
                                        f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);
                                        dup2(f, 1);
                                    } else if (token_one_type.find(h-1)->second == "2>") {
                                        f = open(cmd, O_CREAT|O_RDWR, 0666);
                                        dup2(f, 2); 
                                    } else {
                                        f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);
                                        dup2(f, 0); 
                                    }
                                    


                                    close(pipefd[0]);
                                    dup2(pipefd[1], 1);
                                    close(pipefd[1]);


                                     if (f >= 0) {
                                        std::vector<std::string> ag = all[h-1];                      
                                        const char *cmd = ag[0].c_str();       
                                        const char* ar[ag.size()+1];
                                        for (int i = 0; i < ag.size(); ++i) {
                                            ar[i] = ag[i].c_str();
                                        }
                                        ar[ag.size()] = nullptr;
                                        int r = execvp(cmd, (char**) ar); 

                                        if (r == -1) {
                                            _exit(1);
                                        }
                                    }
                                    _exit(1);

                                } else if (ag[0] != "yes") {
                                    const char* ar[ag.size()+1];
                                    for (int i = 0; i < ag.size(); ++i) {
                                        ar[i] = ag[i].c_str();
                                    }
                                    ar[ag.size()] = nullptr;

                                    
                                    close(pipefd[0]);
                                    dup2(pipefd[1], 1);
                                    close(pipefd[1]);

                                    int r = execvp(cmd, (char**) ar); 

                                    if (r == -1) {                   
                                        _exit(1);
                                    }

                                } else {                                                                        
                                    
                                    close(pipefd[0]);
                                    dup2(pipefd[1], 1);
                                    close(pipefd[1]);


                                    char wbuf[100];
                                    sprintf(wbuf, "y\n");
                                    for (int i = 0; i < 100; ++i) {
                                        ssize_t n = write(1, wbuf, strlen(wbuf));
                                        assert(n == (ssize_t) strlen(wbuf));
                                    }

                                    _exit(1);                                    
                                }
                            }


                            if (start == 0) {
                                close(pipefd[1]);
                            }

                            if (start == 0) {
                                int status;
                                pid_t exited_pid = waitpid(number, &status, 0);
                                assert(exited_pid == number); 
                            }


                            if (i_two != g-1) {
                                int q = pipe(pipefd_two);
                                assert(q == 0);
                            }

                            pid_t p1 = fork();
                            assert(p1 >= 0);
                            
                            if (p1 == 0 && this->op[i_two+1] != 1) {
                                std::vector<std::string> ag = this->all[i_two+1];                      
                                const char *cmd = ag[0].c_str(); 

                                const char* ar[ag.size()+1];
                                for (int i = 0; i < ag.size(); ++i) {
                                    ar[i] = ag[i].c_str();
                                }
                                ar[ag.size()] = nullptr;
                              

                                    dup2(pipefd[0], 0);
                                    close(pipefd[0]);

                                if (i_two != g-1) {
                                    close(pipefd_two[0]);
                                    dup2(pipefd_two[1], 1);
                                    close(pipefd_two[1]);
                                }
                              

                                int r = execvp(cmd, (char**) ar); 

                                if (r == -1) {                   
                                    _exit(1);
                                }

                    
                            } else if (p1 == 0 && this->op[i_two+1] == 1) {

                                // fprintf(stdout, "asdasdasd\n");

                                int h = i_two+2;

                                std::vector<std::string> ag = all[h];                      

                                const char *cmd = ag[0].c_str();  


                                dup2(pipefd[0], 0);
                                close(pipefd[0]);        

                                int f = 0; 

                                if (token_one_type.find(h-1)->second == ">") {
                                    f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);
                                    dup2(f, 1);
                                } else if (token_one_type.find(h-1)->second == "2>") {
                                    f = open(cmd, O_CREAT|O_RDWR, 0666);
                                    dup2(f, 2); 
                                } else {
                                    f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);
                                    dup2(f, 0); 
                                }
                                
                                                       
                                if (f >= 0) {
                                    std::vector<std::string> ag = all[h-1];                      
                                    const char *cmd = ag[0].c_str();       
                                    const char* ar[ag.size()+1];
                                    for (int i = 0; i < ag.size(); ++i) {
                                        ar[i] = ag[i].c_str();
                                    }
                                    ar[ag.size()] = nullptr;
                                    int r = execvp(cmd, (char**) ar); 

                                    if (r == -1) {
                                        _exit(1);
                                    }
                                }
                                _exit(1);

                            }



                            if (i_two != g-1) {
                                close(pipefd_two[1]);
                            }

                            int status_two;
                            pid_t exited_pid_two = waitpid(p1, &status_two, 0);
                            assert(exited_pid_two == p1);

                            // fprintf(stdout, "ddddddddddd\n");
                            
                            
                            close(pipefd[0]);
                 

                            if (i_two != g-1) {
                                pipefd[0] = pipefd_two[0];
                                pipefd[1] = 0;
                            } else {
                                statusus = status_two; 
                            }

                            pipefd_two[0] = 0;
                            pipefd_two[1] = 0;

                            start = 1;
                            i_two += 1;
                        }
                        
            

                        if (this->all.size()-1 == i || (this->op[g] != 5 && this->op[g] != 6)) {
                            _exit(1);
                        }

                        if ((this->op[g] == 5 || this->op[g] == 6) && this->op[g+1] == 4) {
                            _exit(1);
                        }
                       

                        if (statusus == 0) {
                            state = true;
                        } else {
                            state = false;
                        }

                    
                        
                        initial = 1;
                    }
                }

                int n_two = 0;
                if ((this->op[g] == 5 || this->op[g] == 6) && initial == 0) {                            
                    n_two = fork();
                }

                claim_foreground(1);
                if (n_two == 0 && initial == 0 && this->op[g-1] != 1) {     
                    claim_foreground(1);

                    setpgid(getpid(), 1);
///////////////////////////
                    std::vector<std::string> ag = this->all[g];                      

                    const char *cmd = ag[0].c_str();       
                    const char* ar[ag.size()+1];
                    for (int i = 0; i < ag.size(); ++i) {
                        ar[i] = ag[i].c_str();
                    }
                    ar[ag.size()] = nullptr;
                    int r = execvp(cmd, (char**) ar); 

                    if (r == -1) {
                        _exit(1);
                    }
                }


                if (n_two == 0 && initial == 0 && this->op[g-1] == 1) {   
                    std::vector<std::string> ag = all[g];                      
                    const char *cmd = ag[0].c_str();       
                    
                    
                    int f = 0;     
                
                    if (token_one_type.find(g-1)->second == ">") {
                        f = open(cmd, O_CREAT|O_RDWR, S_IRWXU);

                        if (f == -1) {
                            fprintf(stderr,"No such file or directory\n");
                            _exit(1);
                        } 
                    

                        dup2(f, 1);

                    } else if (token_one_type.find(g-1)->second == "2>") {
                        f = open(cmd, O_CREAT|O_RDWR, 0666);

                        if (f == -1) {
                            fprintf(stderr,"No such file or directory\n");
                            _exit(1);
                        } 
                        

                        dup2(f, 2); 
                    } else {
                        f = open(cmd, O_RDWR, S_IRWXU);

                        if (f == -1) {
                            fprintf(stderr,"No such file or directory\n");
                            _exit(1);
                        } 
                

                        dup2(f, 0); 
                    }
                    

                    if (f >= 0) {
                        std::vector<std::string> ag = all[g-1];                      
                        const char *cmd = ag[0].c_str();       
                        const char* ar[ag.size()+1];
                        for (int i = 0; i < ag.size(); ++i) {
                            ar[i] = ag[i].c_str();
                        }
                        ar[ag.size()] = nullptr;
                        int r = execvp(cmd, (char**) ar); 

                        if (r == -1) {
                            _exit(1);
                        }
                    }

                    _exit(1);
                }



                int y = 0;
                int ntwo_status;

                if (this->op[g] == 5 || this->op[g] == 6) { 
                    
                    //fprintf(stdout,"jjjjjjjjjjjjjjjjjj\n");


                    int status;
                    if (initial == 0) {                               
                        pid_t exited_pid = waitpid(n_two, &status, 0);
                        assert(exited_pid == n_two);
                    }
                    ntwo_status = WEXITSTATUS(status);

                    y = fork();
                    if (y == 0) {
                        claim_foreground(1);
                        setpgid(getpid(), 1);

                        if (initial == 0) {
                            if (WIFEXITED(status)) {

                                if ((this->op[g] == 5 && WEXITSTATUS(status) == 0) || (this->op[g] == 6 && WEXITSTATUS(status) == 1)) {
                                    std::vector<std::string> ag = this->all[g+1];                      

                                    const char *cmd = ag[0].c_str();       
                                    const char* ar[ag.size()+1];
                                    for (int i = 0; i < ag.size(); ++i) {
                                        ar[i] = ag[i].c_str();
                                    }
                                    ar[ag.size()] = nullptr;
                                    int r = execvp(cmd, (char**) ar); 

                                    if (r == -1) {
                                        _exit(1);
                                    }
                                }                              
                            } 
                        } else if (initial == 1) {
                         
                            if ((this->op[g] == 5 && state == true) || (this->op[g] == 6 && state == false)) {
                                    std::vector<std::string> ag = this->all[g+1];                      

                                    const char *cmd = ag[0].c_str();       
                                    const char* ar[ag.size()+1];
                                    for (int i = 0; i < ag.size(); ++i) {
                                        ar[i] = ag[i].c_str();
                                    }
                                    ar[ag.size()] = nullptr;
                                    int r = execvp(cmd, (char**) ar); 

                                    if (r == -1) {
                                        _exit(1);
                                    }
                            } 
                        
                        }
                        _exit(1);   
                    }               
                }
                 

                int status;
                pid_t exited_pid = waitpid(y, &status, 0);
                assert(exited_pid == y); 

                if (initial == 1 && this->op[g] == 6 && state == true) {

                } else if (WIFEXITED(status)) {
              
                    if (WEXITSTATUS(status) == 0) {
                        state = true;
                    } else if (WEXITSTATUS(status) == 1) {
                        state = false;
                    }
                } else {
                   
                }

                if (initial == 0 && this->op[g] == 6 && ntwo_status == 0) {
                    state = true;
                    //fprintf(stderr, "wwwwwwwww\n");
                }

            
                g += 1;
                if (this->op[g] == 5 || this->op[g] == 6) {

                } else {
                    _exit(1);
                }

               
                initial = 1;


                if (this->op[g+1] == 4) {
                    _exit(1);
                }

            } while (this->op[g] == 5 || this->op[g] == 6);         
        }

      
        
       

        if (this->op[i] != 3 && this->op[i] != 5 && this->op[i] != 6 && u == 0 && this->op[i] != 1 && this->op[i] != 4) {
            int status;
            pid_t exited_pid = waitpid(n, &status, 0);
            assert(exited_pid == n);  

            claim_foreground(0);
        }   
        claim_foreground(0);
        u = 0;
        if (this->op[i] == 5 || this->op[i] == 6) {                            
                u = 1;             
        }

        if (this->op[i] == 3) {
            not_done.insert(n);                   
        }

        usleep(5000);
    }


    usleep(2000);

    return this->pid;
}


// run(c)
//    Run the command *list* starting at `c`. Initially this just calls
//    `make_child` and `waitpid`; you’ll extend it to handle command lists,
//    conditionals, and pipelines.
//
//    PART 1: Start the single command `c` with `c->make_child(0)`,
//        and wait for it to finish using `waitpid`.
//    The remaining parts may require that you change `struct command`
//    (e.g., to track whether a command is in the background)
//    and write code in `run` (or in helper functions).
//    PART 2: Treat background commands differently.
//    PART 3: Introduce a loop to run all commands in the list.
//    PART 4: Change the loop to handle conditionals.
//    PART 5: Change the loop to handle pipelines. Start all processes in
//       the pipeline in parallel. The status of a pipeline is the status of
//       its LAST command.
//    PART 8: - Choose a process group for each pipeline and pass it to
//         `make_child`.
//       - Call `claim_foreground(pgid)` before waiting for the pipeline.
//       - Call `claim_foreground(0)` once the pipeline is complete.

void run(command* c) {
    c->make_child(0);
        

    //fprintf(stderr, "command::run not done yet\n");
}


// parse_line(s)
//    Parse the command list in `s` and return it. Returns `nullptr` if
//    `s` is empty (only spaces). You’ll extend it to handle more token
//    types.

command* parse_line(const char* s) {
    int type;
    std::string token;
    // Your code here!

    // build the command
    // (The handout code treats every token as a normal command word.
    // You'll add code to handle operators.)
    command* c = nullptr;
    pid_t v = 0;
    while ((s = parse_shell_token(s, &type, &token)) != nullptr) {
        if (!c) {
            c = new command;
        }

        if (token == "&" || token == ";" || token == "&&" || token == "||" || token == "|" || token == "<"
            || token == ">" || token == "2>") {   

            c->all.push_back(c->args);
            c->op.push_back(type);
            if (token == ">" || token == "2>" || token == "<") {
                c->token_one_type[v] = token;
            }
            c->args.clear();

            ++v;
        } else {
            c->args.push_back(token);            
        }  

                  
    }
    if (c != nullptr) {
        if (!c->args.empty()) {
            c->all.push_back(c->args);
            c->op.push_back(2);
        }
        c->args.clear();
    }

    return c;
}


  


int main(int argc, char* argv[]) {
    FILE* command_file = stdin;
    bool quiet = false;

    // Check for '-q' option: be quiet (print no prompts)
    if (argc > 1 && strcmp(argv[1], "-q") == 0) {
        quiet = true;
        --argc, ++argv;
    }

    // Check for filename option: read commands from file
    if (argc > 1) {
        command_file = fopen(argv[1], "rb");
        if (!command_file) {
            perror(argv[1]);
            exit(1);
        }
    }

    // - Put the shell into the foreground
    // - Ignore the SIGTTOU signal, which is sent when the shell is put back
    //   into the foreground
    claim_foreground(0);
    set_signal_handler(SIGTTOU, SIG_IGN);

    // int r = set_signal_handler(SIGINT, signal_handler);

    char buf[BUFSIZ];
    int bufpos = 0;
    bool needprompt = true;

    while (!feof(command_file)) {
        // Print the prompt at the beginning of the line
        if (needprompt && !quiet) {
            printf("sh61[%d]$ ", getpid());
            fflush(stdout);
            needprompt = false;
        }

        // Read a string, checking for error or EOF
        if (fgets(&buf[bufpos], BUFSIZ - bufpos, command_file) == nullptr) {
            if (ferror(command_file) && errno == EINTR) {
                // ignore EINTR errors
                clearerr(command_file);
                buf[bufpos] = 0;
            } else {
                if (ferror(command_file)) {
                    perror("sh61");
                }
                break;
            }
        }

        // If a complete command line has been provided, run it
        bufpos = strlen(buf);
        if (bufpos == BUFSIZ - 1 || (bufpos > 0 && buf[bufpos - 1] == '\n')) {
            if (command* c = parse_line(buf)) {
                run(c);
                delete c;
            }
            bufpos = 0;
            needprompt = 1;
        }

        // Handle zombie processes and/or interrupt requests
        // Your code here!

        set<pid_t>  need_erase;
        for (pid_t n : not_done) {
            int status;
            pid_t exited_pid = waitpid(n, &status, WNOHANG);
            if (exited_pid == n) {            
                need_erase.insert(n);
            }
        }

        for (pid_t n: need_erase) {
            not_done.erase(n);
        }


        
        //assert(r >= 0);
    
      
    }

    return 0;
}


void signal_handler(int signal) {
    (void) signal;
    fprintf(stdout,"signal: %i\n", signal);
    kill(-1, SIGINT);
}