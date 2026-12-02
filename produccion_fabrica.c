#include <stdio.h>

#define max_productos 5

float tiempo_disponible;
float material_disponible;
float material_unidad[max_productos];
float tiempo_unidad[max_productos];
char nombre_producto[max_productos][50];
char nombre_buscado[50];
int demanda_productos[max_productos];
int cantidad_productos = 0;
int detencion = 1;
int eleccion;
float tiempo_total = 0;
float material_total = 0;

void ingresar_nombre(int cantidad_agregar){
    for (int i = cantidad_productos; i < cantidad_productos + cantidad_agregar; i++)
    {
        printf("Ingrese el nombre del producto %i\n", i + 1);
        scanf("%49s", nombre_producto[i]);
        printf("Ingrese la cantidad de %s\n", nombre_producto[i]);
        scanf("%i", &demanda_productos[i]);
        printf("Ingrese el tiempo en minutos requerido para fabricar una unidad de %s\n", nombre_producto[i]);
        scanf("%f", &tiempo_unidad[i]);
        printf("Ingrese la cantidad de material en kilos para fabricar una unidad de %s\n", nombre_producto[i]);
        scanf("%f", &material_unidad[i]);
    }
    cantidad_productos += cantidad_agregar;
}

void detenerse(void){
    detencion = 0;
}

float tiempo_demanda(int cantidad_i){
    return tiempo_unidad[cantidad_i] * demanda_productos[cantidad_i];
}

float material_demanda(int cantidad_i){
    return material_unidad[cantidad_i] * demanda_productos[cantidad_i];
}

int buscar_producto(char nombre_buscado[50]){
    for (int i = 0; i < cantidad_productos; i++)
    {
        int j = 0;
        while (nombre_buscado[j] == nombre_producto[i][j])
        {
            if (nombre_buscado[j] == '\0')
            {
                return i;
            }
            j++;
        }
    }
    return -1;
}

void editar_producto(char nombre_buscado[50]){
    int i = buscar_producto(nombre_buscado);
    if (i == -1)
    {
        printf("Producto no encontrado\n");
        return;
    }

    printf("Ingrese la nueva demanda del producto:\n");
    scanf("%i", &demanda_productos[i]);
    printf("Ingrese el nuevo tiempo en minutos por unidad:\n");
    scanf("%f", &tiempo_unidad[i]);
    printf("Ingrese la nueva cantidad de material en kilos por unidad:\n");
    scanf("%f", &material_unidad[i]);
    printf("Ingrese el nuevo nombre del producto:\n");
    scanf("%49s", nombre_producto[i]);
}

void remover_producto(char nombre_buscado[50]){
    int posicion = buscar_producto(nombre_buscado);
    if (posicion == -1)
    {
        printf("Producto no encontrado\n");
        return;
    }

    for (int i = posicion; i < cantidad_productos - 1; i++)
    {
        demanda_productos[i] = demanda_productos[i + 1];
        tiempo_unidad[i] = tiempo_unidad[i + 1];
        material_unidad[i] = material_unidad[i + 1];
        for (int j = 0; j < 50; j++)
        {
            nombre_producto[i][j] = nombre_producto[i + 1][j];
        }
    }
    cantidad_productos--;
}

int main(){
    int cantidad_agregar;
    int posicion;

    printf("Ingrese la cantidad de tiempo en minutos a invertir en la produccion\n");
    scanf("%f", &tiempo_disponible);
    printf("Ingrese las existencias de materiales de la empresa en kilos\n");
    scanf("%f", &material_disponible);

    while (detencion == 1)
    {
        printf("\n=== MENU DE PRODUCTOS ===\n1. Añadir producto\n2. Buscar producto\n3. Editar producto\n4. Eliminar producto\n5. Finalizar\nElige una opcion: ");
        if (scanf("%i", &eleccion) != 1)
        {
            return 1;
        }

        switch (eleccion) {
        case 1:
            printf("Cuantos productos va a agregar?\n");
            scanf("%i", &cantidad_agregar);
            if (cantidad_agregar < 1 || cantidad_agregar > max_productos - cantidad_productos)
            {
                printf("Cantidad invalida. Puede agregar hasta %i productos\n", max_productos - cantidad_productos);
                break;
            }
            ingresar_nombre(cantidad_agregar);
            break;

        case 2:
            printf("Que producto desea buscar, escriba el nombre exacto\n");
            scanf("%49s", nombre_buscado);
            posicion = buscar_producto(nombre_buscado);
            if (posicion == -1)
            {
                printf("Producto no encontrado\n");
            } else {
                printf("La demanda del producto es: %i\n", demanda_productos[posicion]);
                printf("El tiempo consumido por este producto es: %.2f minutos\n", tiempo_demanda(posicion));
                printf("La cantidad de material que necesita este producto es: %.2f kilos\n", material_demanda(posicion));
            }
            break;

        case 3:
            printf("Que producto desea editar, escriba el nombre exacto\n");
            scanf("%49s", nombre_buscado);
            editar_producto(nombre_buscado);
            break;

        case 4:
            printf("Que producto desea eliminar, escriba el nombre exacto\n");
            scanf("%49s", nombre_buscado);
            remover_producto(nombre_buscado);
            break;

        case 5:
            for (int i = 0; i < cantidad_productos; i++)
            {
                tiempo_total += tiempo_demanda(i);
                material_total += material_demanda(i);
            }

            printf("La cantidad de tiempo total de los productos es: %.2f minutos\n", tiempo_total);
            printf("La cantidad de material total de los productos es: %.2f kg\n", material_total);
            if (tiempo_total > tiempo_disponible || material_total > material_disponible)
            {
                printf("No es posible fabricar todos los productos porque requieren mas tiempo o mayor cantidad de material\n");
            } else {
                printf("Es posible fabricar todos los productos\n");
            }
            detenerse();
            break;

        default:
            printf("Opcion invalida.\n");
            break;
        }
    }
    return 0;
}
