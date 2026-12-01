from socket import *
#create a UDP socket
serverSocket = socket(AF_INET, SOCK_DGRAM)
#Bind the socket to the local IP and port
serverIP = '127.0.0.1'
serverPort = 12456
serverAddress = (serverIP, serverPort)
serverSocket.bind(serverAddress)
print ('The server is ready to receive')
while True:
    #Receive a byte string up to 2048 bytes long from the socket 
    # The sender address is attached to the message
    messageBytes, clientAddress = serverSocket.recvfrom(2048)
    message = messageBytes.decode("utf-8")
    print(f'Message received from {message}')
    #Multiply the numbers
    numbers = message.split(',')
    product = 1.0
    for number in numbers:
        product *= float(number)

    if product.is_integer():
        modifiedMessage = str(int(product))
    else:
        modifiedMessage = str(product)
    #Send the product to the client
    serverSocket.sendto(modifiedMessage.encode("utf-8"), clientAddress)
    print(f'Message sent to client = {modifiedMessage}')
    #Close the socket
    serverSocket.close()
