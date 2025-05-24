# Laboratorio 4 Redes y Sistemas Distribuidos

Integrantes: Valentino Rimada , Luca Maccioni , Agustin Melo , Angelo Zoppetti

## Indice
- [Introduccion](#introduccion)
- [Modelo de red](#modelo-de-red)
- [Tarea Analisis](#tarea-analisis)
   - [Caso 1](#caso-1)
   - [Caso 2](#caso-2)


## Introduccion
En este informe estaremos analizando y desarrollando un modelo de transferencias de datos dentro de una red con forma de anillo. Analizaremos un protocolo de enrutamiento muy simple, para despues implementar nuestro propio algorimo (el cual sera mas eficiente que el original).

## Modelo de red:
![Modelo de red](/Graficos/analisis/ModeloDeRedXD.png)

## Tarea Analisis
### Caso 1:

```
Node[0] y Node[2] transmitiendo datos a Node[5]

Network.node[0].app.interArrivalTime = exponential(1)
Network.node[0].app.packetByteSize = 125000
Network.node[0].app.destination = 5

Network.node[2].app.interArrivalTime = exponential(1)
Network.node[2].app.packetByteSize = 125000
Network.node[2].app.destination = 5
```
| **Tamaño Buffer de los nodos** | |
| ------------ | ------------- |
|![BufferNodeSize](/Graficos/analisis/BuffersCaso1.svg) | Como podemos ver en este gráfico el buffer del nodo[0] tiene un crecimiento lineal a medida que la simulacion va avanzando, pues esta recibiendo informacion del nodo[2] a la vez que genera la propia(Recibe 1 paquete por segundo y envia cada 2). Ademas podemos darnos cuenta que se generan mas rapido paquetes de los que se envian, pues el buffer del node2 tambien se va incrementando (aunque en menor medida, pues no le llega mas informacion ademas de la propia). Como podemos ver en el resto de buffers, apenas recibe un paquete lo envia. Variando su capacidad siempre entre 0 y 1 |
| **Delay del buffer node5** | |
|![DelaydelBufferNode5](/Graficos/analisis/DelayNode5Caso1%201%20copy.svg)| Todo esto lo podemos ver reflejado en el delay del node[5], que representa el tiempo de salida desde su origen al destino, los paquetes empiezan a llegar cada vez mas lento. Pues se quedan esperando para salir en el buffer del nodo[0] debido al trafico  |


### Caso 2: 
```
Todos los nodos excepto el Node[5] transmitiendo datos a Node[5]

Network.node[{0,1,2,3,4,6,7,8}].app.interArrivalTime = exponential(1)
Network.node[{0,1,2,3,4,6,7,8}].app.packetByteSize = 12500
Network.node[{0,1,2,3,4,6,7,8}].app.destination = 5
```

|Imagen segun _interArrivalTime_  | Explicación |
| ------ | ------ |
|  |  |
