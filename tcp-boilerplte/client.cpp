#include<bits/stdc++.h>
#include<unistd.h>
#include<arpa/inet.h>

using namespace std;

int main() {
    int sock;
    sockaddr_in server_addr{};
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM , 0);

    if(sock <= 0){
        cout<< "error"<< endl;
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    if(inet_pton(AF_INET, "127.0.0.1" , &server_addr.sin_addr)<=0){
        cout<<"error in inetpton \n";
        return -1;
    }

    if(connect(sock , (sockaddr*)&server_addr , sizeof(server_addr))<0){
        cout<< "error in connect \n";
    }
    
    char* msg = "hello from client \n";
    send(sock , msg, strlen(msg), 0);

    read(sock , buffer , sizeof(buffer));
    cout<< "message from server"<< buffer<< endl;

    return 0;

}