#include<bits/stdc++.h>
#include<arpa/inet.h>
#include<unistd.h>

using namespace std;

int main(){

    int server_fd;
    sockaddr_in address{};

    server_fd = socket(AF_INET , SOCK_STREAM , 0);

    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);

    if(bind(server_fd, (sockaddr*) &address , sizeof(address)) < 0){
        cout<< "error in binding the socket"<<endl;
        return 0;
    }

    listen(server_fd, 3);

    socklen_t addresslen = sizeof(address);
    int new_sock = accept(server_fd , (sockaddr*)&address, &addresslen );

    char buffer[1024];
    read (new_sock , buffer, sizeof(buffer));
    cout<< "message received from client -> " << buffer<< endl;

    char* msg = "hello from server, your message received";
    send(new_sock , msg, strlen(msg) , 0);

    close(new_sock);
    close(server_fd);


    return 0;
}