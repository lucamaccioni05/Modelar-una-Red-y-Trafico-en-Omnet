# Laboratorio 4 Redes y Sistemas Distribuidos

Integrantes: Valentino Rimada , Luca Maccioni , Agustin Melo , Angelo Zoppetti

## Indice
- [Introduccion](#introduccion)
- [Modelo de red](#modelo-de-red)
- [Tarea Analisis](#tarea-analisis)
   - [Caso 1](#caso-1-p1)
   - [Caso 2](#caso-2-p1)
- [Tarea Diseño](#tarea-diseño)
   - [Nuestro algoritmo](#nuestro-algoritmo)
   - [Caso 1](#caso-1-p2)
   - [Caso 2](#caso-2-p2)
- [Carga Ofrecida vs Carga Útil](#carga-ofrecida-vs-carga-util)
- [Conclusion Final](#conclusion-final)

## Introduccion
En este informe estaremos analizando y desarrollando un modelo de transferencias de datos dentro de una red con forma de anillo. Analizaremos un protocolo de enrutamiento muy simple, para despues implementar nuestro propio algorimo (el cual sera mas eficiente que el original).

## Modelo de red:
![Modelo de red](/Graficos/analisis/ModeloDeRedXD.png)

## Tarea Analisis
### Caso 1 p1:

```
Node[0] y Node[2] transmitiendo datos a Node[5]

Network.node[0].app.interArrivalTime = exponential(1)
Network.node[0].app.packetByteSize = 125000
Network.node[0].app.destination = 5

Network.node[2].app.interArrivalTime = exponential(1)
Network.node[2].app.packetByteSize = 125000
Network.node[2].app.destination = 5

Paquetse enviados: 390
Paquetes recibidos: 196
```

| **Tamaño Buffer de los nodos** | |
| ------------ | ------------- |
|![DelaydelBufferNode5](/Graficos/analisis/BuffersCaso1.svg)|  Como podemos ver en este gráfico el buffer del nodo[0] tiene un crecimiento lineal a medida que la simulacion va avanzando, pues esta recibiendo informacion del nodo[2] a la vez que genera la propia(Recibe 1 paquete por segundo y envia cada 2). Ademas podemos darnos cuenta que se generan mas rapido paquetes de los que se envian, pues el buffer del node2 tambien se va incrementando (aunque en menor medida, pues no le llega mas informacion ademas de la propia). En el resto de buffers, apenas recibe un paquete lo envia. Variando su capacidad siempre entre 0 y 1 |

| **Delay del buffer node5** | |
| ------------ | ------------- |
|![DelaydelBufferNode5](/Graficos/analisis/DelayNode5Caso1%201%20copy.svg)| Todo esto lo podemos ver reflejado en el delay del node[5], que representa el tiempo de salida desde su origen al destino, los paquetes empiezan a llegar cada vez mas lento. Pues se quedan esperando para salir en el buffer del nodo[0] debido al trafico |


| **Conclusiones caso1** | |
| ------------ | ------------- |
| Este sistema de enrutamiento es muy poco eficiente y efectivo, pues no esta aprovechando la topologia de la red para el envio de paquetes, sobrecargandola  y no aprovechando todos los recursos que tiene. A lo largo de toda la simulacion se envian 390 paquetes, pero solamente se reciben 196, pues todo el resto estan esperando en el buffer del nodo[0], haciendo que esta implementacion sea muy poco optima. Esto claramente puede ser mejorado, lo cual lo estaremos viendo el la "Tarea de diseño" mas adelante |

### Caso 2 p1: 
```
Todos los nodos excepto el Node[5] transmitiendo datos a Node[5]

Network.node[{0,1,2,3,4,6,7,8}].app.interArrivalTime = exponential(1)
Network.node[{0,1,2,3,4,6,7,8}].app.packetByteSize = 12500
Network.node[{0,1,2,3,4,6,7,8}].app.destination = 5

exp(1)
Enviados: 1378
Recibidos: 199

exp(7)
Enviados: 220
Recibidos: 199

```

|Explicacion general caso 2 | |
| ------ | ------ | 
|![BufferNodesSizeCaso2](/Graficos/analisis/caso2buffersparte1.svg)|
![DelayCaso2](/Graficos/analisis/delayNodo5caso2parte1.svg) | 
|En este segundo experimento, en el que enviamos paquetes desde todos los nodos, en un primer momento podemos notar que a medida que transcurre la simulacion empiezan a llegar cada vez menos paquetes... Esto ocurre por un  gran problema de congestion en la red. El buffer de todos los nodos se llenan y empiezan a generar mucho trafico. Basicamente, sucede el mismo efecto que en el caso anterior con los nodos [0] y [2] (pero en este caso, cada nodo recibe constantemente paquetes no solo de su capa de aplicacion, sino que tambien de todos los demas). A raiz de esto, todos los buffers se empiezan a saturar (como lo podemos ver en la imagen). Llevando a que se generen 1378 paquetes y solamente se reciban 199, perdiendose muchisimos paquetes en el medio|

|Imagen segun _interArrivalTime_  | Explicación |
| ------ | ------ | 
|![BufferNodesSizeCaso2](/Graficos/analisis/caso2buffersParte1exp01.svg) | Aqui cambiamos el intervalo de generacion de paquetes a uno menor de exponencial(0.1). Lo que podemos observar en este caso, es como los buffers de todos los nodos incrementan en tamaño de manera totalmente abrupta, llegando hasta casi 2000 paquetes, 10 veces mayor que el caso en el exponencial(1). Esto se debe a que al generarse paquetes en tan poco tiempo, los buffers se van saturando al enviar los paquetes en un tiempo mayor. |
|![BufferNodesSizeCaso2EXP3](/Graficos/analisis/caso2buffersExp3.svg)| A diferencia del caso anterior, donde tenemos un intervalo de generacion de datos de exponencial(1), ahora tenemos uno de exponencial(3); lo que significa que los buffers tienen mas tiempo en manejar los paquetes entrantes. Esto lo podemos ver, pues los buffers de los nodos[{4, 3, 2}], ya no se llenan, sino que varia su cantidad oscila en un intervalo. Aunque tambien podemos ver que no es suficiente para que haya equilibrio en la red. Los buffers de los nodos[{1, 0, 7, 6}] si se llenan|
|![BufferNodesSizeCaso2EXP6](/Graficos/analisis/caso2buffersExp6.svg)| Como podemos ver,en este caso con tiempo de generacion de intervalo de exponencial(6), al generarse paquetes cada menor tiempo, los buffers que reciben menos paquetes (node[4] , node[3] , node[2] , etc), no llegan a saturarse, y empieza a haber un equilibrio en sus buffers (pues se llena y se vacia). Aunque podamos ver mayor estabilidad en la red, el _interArrivalTime_ no es lo suficientemente grande como para que haya estabilidad total.|
|![BuffersSizesCaso2interval7](/Graficos/analisis/caso2buffersCaso2Parte1Exp7.svg)| En este caso con un intervalo de generacion de paquetes de exponencial(7), los buffers tienen mas tiempo en manejar los paquetes entrantes por lo tanto no se genera trafico en la red y el tamaño de los buffers no aumenta practicamente en lo absoluto. En la imagen podemos ver como a lo largo de la simulacion el tamaño maximo de buffer que se alcanza es de 10, al compararlo con casos anteriores podemos determinar que es practicamente nulo. Aqui podemos decir que en este caso **se puede garantiza estabilidad total** en la red debido a que se van auto-regulando los tamaños de los buffers y ninguno se satura. Logrando que no se pierdan tantos paquetes como antes, pues se generan 220 paquetes, y se reciben 196



| **Conclusiones caso2** | |
| ------------ | ------------- |
|![DelayNodo5exp1](/Graficos/analisis/delayNodo5caso2exp01.svg)|![DelayNodo5exp7](/Graficos/analisis/delayNodo5Exp7.svg)|

El delay medio esta completamente atado a la saturacion de los buffers de toda la red, a medida que pasa la simulacion llegan menos paquetes (Primera imagen). Pero al lograr estabilizarse la red, el delay nunca aumenta (segunda imagen), se mantiene estable, por ende los paquetes van llegando a medida que se van mandando.

## Tarea Diseño

### Nuestro algoritmo

 
| incializacion de "helloPkt" | eleccion del Lnk |
| ------------ | ------------- |
| ![HelloPktInitialize](Graficos/diseño/helloPktInit.png)| ![eleccionLnk](Graficos/diseño/Lnk.png)|

Nuestro algoritmo se basa en una idea simple, sabiendo de antemano la topologia de la red (una red anillo), mandamos un paquete de reconocimiento que nos diga la distancia del nodo origen al resto de nodos. Usamos esa informacion decidiendo la mejor manera de mandar los mensajes eligiendo Lnk[0] o Lnk[1].
#### primer paso:
 Inicializamos el paquete "helloPkt" con el nodo inicial y el destino, los cuales son el mismo, el tipo de paquete (elegimos el tipo 11 porque si elegiamos un valor <=7 lo tomaba como el indice) y luego inicializamos 2 arrays de tamano 300 (en caso de que no sepamos el tamano y este sea muy grande) en (-1) uno para los paquetes de reconocimiento ("array") y otro para cada nodo ("routingVector"). 
 #### segundo paso:
 Mandamos el paquete por Lnk[0], cuando un nodo, que no es el destino/origen, recibe el paquete de reconocimiento itera el "array", y cuando encuentra un indice cuyo valor es igual a (-1) lo cambia por su nombre y lo manda por Lnk[0], asi todos los nodos "firman" hasta que llega a destino Sabemos que el paquete le va a llegar al nodo destino por Lnk[1] ya que suponemos la topologia de la red, ademas contendra un array con todos los nodos que conforman la red y en orden. 
 #### tercer paso:
 Copiamos los datos del "array" al "routingVector", obtenemos el tamano de la red y desechamos el paquete. Con estos datos, podemos elegir por donde mandar el paquete por el camino mas optimo, esto lo hacemos obteniendo el indice del nodo destino del vector de enrutamiento del nodo actual y esa posicion chequeamos: si es < (tamano de red/2) lo mandamos por Lnk[0] de lo contrario usamos Lnk[1].
#### fallos de este algoritmo:
A la misma vez que se estan mandando los "helloPkt" se estan enviando los msg, por lo que perdemos esos paquetes, una solucion seria que mientras no se conozca la red, guardamos en un buffer estos paquetes y los enviamos a la app en el momento que terminamos de computar el vector de enrutamiento.

### Caso 1 p2:
```
Node[0] y Node[2] transmitiendo datos a Node[5]

Network.node[0].app.interArrivalTime = exponential(1)
Network.node[0].app.packetByteSize = 125000
Network.node[0].app.destination = 5

Network.node[2].app.interArrivalTime = exponential(1)
Network.node[2].app.packetByteSize = 125000
Network.node[2].app.destination = 5

Metricas de paquetes:
node5PktReceived = 379
    node0Sent = 201
    node2Sent = 189
```



| **Buffer de los nodos[0 y 2]** | **Delay de los paquetes** |
| ------------ | ------------- |
| ![BuffersNode0y2](/Graficos/diseño/Case1BuffersNodes0-2.svg) | ![Delaynode5](/Graficos/diseño/Case1Node5Delay.svg)|

Volvemos a este caso inicial en el cual dos nodos[0 , 2] envian informacion al nodo[5]... Pero esta vez, con nuestro algoritmo implementado, los nodos toman la desicion de enviar los paquetes por el camino mas corto, evitando la saturacion que ocurria antes en el buffer del nodo[0], pues ya no recibe los paquetes generados por el nodo[2] (como podemos ver en el grafico, el nodo[0] tiene casi la misma saturacion que el nodo[2], simplemente su generacion de paquetes). Esto implica mayor llegada de paquetes y que los paquetes enviados llegan sin mucha demora, podemos notar una gran diferencia con la parte 1 en el delay, pues antes tenian que esperar en el buffer del nodo[0]. Ahora ya no tienen que esperar por saturacion, y la cantidad de paquetes enviados ( node0Sent = 201 ; node2Sent = 189), es practicamente igual a los recibidos (node5PktReceived = 379).

### Caso 2 p2:
```
Todos los nodos excepto el Node[5] transmitiendo datos a Node[5]

Network.node[{0,1,2,3,4,6,7,8}].app.interArrivalTime = exponential(1)
Network.node[{0,1,2,3,4,6,7,8}].app.packetByteSize = 12500
Network.node[{0,1,2,3,4,6,7,8}].app.destination = 5

Metricas de paquetes:
Caso exp(1)
node5PktReceived = 1377
    node0Sent = 204
    node1Sent = 196
    node2Sent = 225
    node3Sent = 187
    node4Sent = 195
    node6Sent = 165
    node7Sent = 206

```

Para este analisis volveremos a utilizar como metrica la saturacion de los buffers a medida que va corriendo la simulacion. 

Ahora, con nuestro algoritmo de enrutamiento, no existe un unico camino hacia el nodo destino, sino que existen dos (en esta topologia), por lo que la saturacion se va a ver reducida.


|Imagen segun _interArrivalTime_  | Explicación |
| ------ | ------ | 
|![BuffersSizesCaso2interval7](/Graficos/diseño/bufferAllNodesCaso2Parte2.svg)| Exponencial(1)|
|![BuffersSizesCaso2interval7](/Graficos/diseño/DelayNodo5.svg)| Delay nodo[5]|

Al funcionar el algoritmo, como los nodos toman la desicion de enviar paquetes por la ruta mas optima podemos distinguir que la estabilidad en la red se alcanza con una generacion de paquetes mayor (exponencial(1)) que sin nuestra implementacion (exponencial(7)), esto es muy bueno, pues llegan mas paquetes en menor tiempo. Y al igual que en la parte 1, el delay de los paquetes esta atado exclusivamente a la saturacion de los buffers, como los buffers no se saturan, podemos ver que la llegada de paquetes es practicamente siempre igual!!

## Carga Ofrecida vs Carga Útil:

| **Carga Ofrecida vs Carga Útil Caso 1** | **Carga Ofrecida vs Carga Útil Caso 2** |
| ------------ | ------------- |
| ![COvdCUCase1](/Graficos/CargaOfrecidaVsCargaUtilCaso1.png) | ![COvdCUCase1](/Graficos/CargaOfrecidaVsCargaUtilCaso2.png)|

Mediante esta métrica podemos observar la eficiencia del sistema frente a carga creciente.
Ambos gráficos muestran una comparativa entre el sistema base y el sistema final (con el algoritmo implementado) el de la izquierda corresponde al caso 1 (solo los Nodos 0 y 2 envían paquetes al Nodo 5) y el de la derecha corresponde al caso 2 (todos los nodos envían paquetes al Nodo 5). El eje X muestra la cantidad de paquetes ENVIADOS por segundo mientras que el eje Y representa la cantidad de paquetes RECIBIDOS por segundo.
En ambos casos podemos concluir que el sistema final (con el algoritmo implementado) se desenvuelve mejor que el sistema base, soportando el aumento de la carga ofrecida de manera mas eficiente que el sistema base.
Como se puede observar en ambos casos el sistema final se "plancha" con una carga util de aproximadamente 2 paquetes por segundo lo cual dobla el desempeño del sistema base.


## Conclusion Final:

A lo largo de este laboratorio, se analizaron distintos escenarios de enrutamiento dentro de una red con topología de anillo, identificando los problemas clave relacionados con la saturación de buffers, pérdida de paquetes y tiempos de espera elevados.

y muy resumidamente este trabajo permitió demostrar cómo un diseño de enrutamiento adecuado y adaptado a la topología de la red puede mejorar notablemente la eficiencia del sistema, resaltando la importancia de las decisiones de ingeniería en redes distribuidas.
