import os
lista=["pichula","pico","tula","pilin"]

def mostrarLista():
    print(lista)

def agregarElemento():
    elemento=input("Ingrese el elemento a agregar: \n")
    lista.append(elemento)
    print("Elemento agregado")

def buscarElemento():
    elemento=input("Ingrese elemento a buscar: \n")
    bandera=elemento in lista
    if(bandera):
        print((elemento), "Se encuentra en la lista")
    else:
        print((elemento), "No se encuentra en la lista")

def borrarElemento():
    elemento=input("Ingrese el elemento a eliminar: \n")
    cont=lista.count(elemento)
    if(cont==0):
        print((elemento)," No se encuentra en la lista")
    else:
        for x in range(cont):
            lista.remove(elemento)
        print("Elemento eliminado")

def default():
    print("Ingrese una opción dentro de las posibles")


switch={1:mostrarLista,2:agregarElemento,3:buscarElemento,4:borrarElemento}
respuesta="S"

while(respuesta):
    print("Opción [1] : Mostrar Lista")
    print("Opción [2] : Agregar elementos a la lista")
    print("Opción [3] : Buscar elementos en la lista")
    print("Opción [4] : Borrar elementos en la lista")
    opcion=int(input("Ingrese su opción\n"))
    switch.get(opcion,default)()
    respuesta=input("¿Ingresar nuevamente al menú? S=SI, N=NO\n")
    respuesta=respuesta.lower()
    os.system("cls")