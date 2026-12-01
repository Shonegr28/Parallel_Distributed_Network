from socket import *
#create a UDP socket
clientSocket = socket(AF_INET, SOCK_DGRAM)
#Bind the socket is optional on the client side
clientSocket.connect(("127.0.0.1", 12456))
#Input a message and encode it to a byte string in the UFT-8 format
message = input('Input comma-separated numbers: ')
messageBytes = message.encode("utf-8")
# sends the message through the client socket 
# the destination address is specified by a tuple of IP address and port number
serverIP = '127.0.0.1'
serverPort = 12456
serverAddress = (serverIP, serverPort)
clientSocket.sendto(messageBytes, serverAddress)
#receive the response from the server
response, serverAddress = clientSocket.recvfrom(2048)
responseBytes = response.decode("utf-8")
print('From Server:', responseBytes)
#close the socket
clientSocket.close()