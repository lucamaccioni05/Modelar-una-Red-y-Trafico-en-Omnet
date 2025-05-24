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
|![DelaydelBufferNode5](/Graficos/analisis/BuffersCaso1.svg)|  Como podemos ver en este gráfico el buffer del nodo[0] tiene un crecimiento lineal a medida que la simulacion va avanzando, pues esta recibiendo informacion del nodo[2] a la vez que genera la propia(Recibe 1 paquete por segundo y envia cada 2). Ademas podemos darnos cuenta que se generan mas rapido paquetes de los que se envian, pues el buffer del node2 tambien se va incrementando (aunque en menor medida, pues no le llega mas informacion ademas de la propia). Como podemos ver en el resto de buffers, apenas recibe un paquete lo envia. Variando su capacidad siempre entre 0 y 1 |

| **Delay del buffer node5** | |
| ------------ | ------------- |
|![DelaydelBufferNode5](/Graficos/analisis/DelayNode5Caso1%201%20copy.svg)| Todo esto lo podemos ver reflejado en el delay del node[5], que representa el tiempo de salida desde su origen al destino, los paquetes empiezan a llegar cada vez mas lento. Pues se quedan esperando para salir en el buffer del nodo[0] debido al trafico |




### Caso 2: 
```
Todos los nodos excepto el Node[5] transmitiendo datos a Node[5]

Network.node[{0,1,2,3,4,6,7,8}].app.interArrivalTime = exponential(1)
Network.node[{0,1,2,3,4,6,7,8}].app.packetByteSize = 12500
Network.node[{0,1,2,3,4,6,7,8}].app.destination = 5
```

|Explicacion general caso 2 | |
| ------ | ------ | 
|![BufferNodesSizeCaso2](/Graficos/analisis/caso2buffersparte1.svg)|
![DelayCaso2](/Graficos/analisis/delayNodo5caso2parte1.svg) | 
|En este segundo experimento, en el que enviamos paquetes desde todos los nodos en un primer momento podemos notar que a medida que transcurre la simulacion los paquetes empiezan a llegar cada vez menos... Esto ocurre por un  gran problema de congestion en la red. El buffer del nodo[6] (justo el anterior al nodo[5]), se llena y empieza a generar mucho trafico, pues esta recibiendo no solo sus paquetes generados, sino que tambien de todos los otros. Basicamente, sucede el mismo efecto que en el caso anterior con los nodos [0] y [2] (pero en este caso, cada nodo recibe constantemente paquetes no solo de su capa de aplicacion, sino que tambien de todos los demas). A raiz de esto, todos los buffers se empiezan a saturar (como lo podemos ver en la imagen). Llevando a que se generen X paquetes y solamente se reciban Y|

|Imagen segun _interArrivalTime_  | Explicación |
| ------ | ------ | 
|![BufferNodesSizeCaso2](/Graficos/analisis/caso2buffersParte1exp01.svg) | Aqui cambiamos el intervalo de generacion de paquetes a uno menor de exponencial(0.1). Lo que podemos observar en este caso, es como los buffers de todos los nodos incrementan en tamaño de manera totalmente abrupta, llegando hasta casi 2000 paquetes, 10 veces mayor que el caso en el exponencial(1). Esto se debe a que al generarse paquetes en tan poco tiempo, los buffers se van saturando al enviar los paquetes en un tiempo mayor. |
|![BufferNodesSizeCaso2EXP3](/Graficos/analisis/caso2buffersExp3.svg)| A diferencia del caso anterior, donde tenemos un intervalo de generacion de datos de exponencial(1), ahora tenemos uno de exponencial(3); lo que significa que los buffers tienen mas tiempo en manejar los paquetes entrantes. Esto lo podemos ver, pues los buffers de los nodos[{4, 3, 2}], ya no se llenan, sino que varia su cantidad oscila en un intervalo. Aunque tambien podemos ver que no es suficiente para que haya equilibrio en la red. Los buffers de los nodos[{1, 0, 7, 6}] si se llenan|
|![BufferNodesSizeCaso2EXP6](/Graficos/analisis/caso2buffersExp6.svg)| Como podemos ver,en este caso con tiempo de generacion de intervalo de exponencial(6), al generarse paquetes cada menor tiempo, los buffers que reciben menos paquetes (node[4] , node[3] , node[2] , etc), no llegan a saturarse, y empieza a haber un equilibrio en sus buffers (pues se llena y se vacia). Aunque podamos ver mayor estabilidad en la red, el _interArrivalTime_ no es lo suficientemente grande como para que haya estabilidad total.|
|![BuffersSizesCaso2interval7](/Graficos/analisis/caso2buffersCaso2Parte1Exp7.svg)| En este caso con un intervalo de generacion de paquetes de exponencial(7), los buffers tienen mas tiempo en manejar los paquetes entrantes por lo tanto no se genera trafico en la red y el tamaño de los buffers no aumenta practicamente en lo absoluto. En la imagen podemos ver como a lo largo de la simulacion el tamaño maximo de buffer que se alcanza es de 10, al compararlo con casos anteriores podemos determinar que es practicamente nulo. Aqui podemos decir que en este caso **se puede garantiza estabilidad total** en la red debido a que se van auto-regulando los tamaños de los buffers y ninguno se satura.



