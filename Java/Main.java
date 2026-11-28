import java.util.Scanner;

public class SimulacionMonitoreoRioJubones {
    static Scanner entrada = new Scanner(System.in);
    static final int LIMITE = 5;

    static boolean validarNivel(double nivel, double maximo) {
        return nivel >= 0 && nivel <= maximo;
    }

    static String clasificarNivel(double nivel) {
        if (nivel < 50) return "NORMAL";
        if (nivel < 100) return "PRECAUCION";
        if (nivel < 150) return "ALERTA";
        return "CRITICO";
    }

    static boolean validarTemperatura(double temp, double maximo) {
        return temp >= 0 && temp <= maximo;
    }

    static String clasificarTemperatura(double temp) {
        if (temp < 15) return "FRIA";
        if (temp < 28) return "TEMPLADA";
        if (temp < 35) return "CALIDA";
        return "MUY ALTA";
    }

    static boolean validarTurbidez(double turb, double maximo) {
        return turb >= 0 && turb <= maximo;
    }

    static String clasificarTurbidez(double turb) {
        if (turb < 25) return "CLARA";
        if (turb < 100) return "MODERADA";
        if (turb < 500) return "TURBIA";
        return "MUY TURBIA";
    }

    // Sensor de luz: el usuario ingresa manualmente el valor en lux.
    static boolean validarIluminacion(double lux, double maximo) {
        return lux >= 0 && lux <= maximo;
    }

    static String clasificarIluminacion(double lux) {
        // Menos de 1000 lux = NOCHE; 1000 lux o mas = DIA.
        if (lux < 1000) return "NOCHE";
        return "DIA";
    }

    static double calcularPromedio(double suma, int cantidad) {
        if (cantidad > 0) return suma / cantidad;
        return 0;
    }

    static void mostrarMenu() {
        System.out.println("========== MONITOREO DEL RIO JUBONES ==========");
        System.out.println("1. Registrar lectura del nivel del rio");
        System.out.println("2. Consultar estado actual del rio");
        System.out.println("3. Consultar historial de niveles");
        System.out.println("4. Identificar aumentos importantes");
        System.out.println("5. Consultar alertas generadas");
        System.out.println("6. Mostrar estadisticas y evolucion");
        System.out.println("7. Finalizar programa");
        System.out.println("===============================================");
    }

    static void mostrarEstado(double nivel, String estado, String compuerta,
            double temp, String estadoTemp, double turb, String estadoTurb,
            double lux, String estadoLuz) {
        System.out.println("ESTADO ACTUAL DEL RIO");
        System.out.println("Nivel del agua: " + nivel + " cm");
        System.out.println("Estado actual: " + estado);
        System.out.println("Estado de la compuerta: " + compuerta);
        System.out.println("Temperatura del agua: " + estadoTemp + " (" + temp + " C)");
        System.out.println("Turbidez del agua: " + estadoTurb + " (" + turb + " NTU)");
        System.out.println("Iluminacion ambiental: " + lux + " lux - " + estadoLuz);
    }

    static double leerNumero(String mensaje) {
        while (true) {
            System.out.println(mensaje);
            if (entrada.hasNextDouble()) return entrada.nextDouble();
            System.out.println("Entrada no valida. Ingrese un numero.");
            entrada.next();
        }
    }

    public static void main(String[] args) {
        double[] dato = new double[LIMITE];
        double[] temperaturas = new double[LIMITE];
        double[] turbideces = new double[LIMITE];
        double[] iluminaciones = new double[LIMITE];

        String[] estados = new String[LIMITE];
        String[] estadosTemp = new String[LIMITE];
        String[] estadosTurb = new String[LIMITE];
        String[] estadosLuz = new String[LIMITE];
        String[] compuertas = new String[LIMITE];
        boolean[] alertas = new boolean[LIMITE];

        int conta = 0;
        int contadorAlertas = 0;
        boolean simulacion = true;

        while (simulacion) {
            mostrarMenu();
            int num = (int) leerNumero("Seleccione una opcion:");

            switch (num) {
                case 1:
                    if (conta < LIMITE) {
                        double nivel;
                        do {
                            nivel = leerNumero("Ingrese el nivel del rio en centimetros:");
                            if (validarNivel(nivel, 200))
                                System.out.println("dato valido");
                            else
                                System.out.println("Dato no valido. Ingrese un valor entre 0 y 200.");
                        } while (!validarNivel(nivel, 200));

                        double temperatura;
                        do {
                            temperatura = leerNumero("Ingrese la temperatura del agua (C):");
                            if (validarTemperatura(temperatura, 50))
                                System.out.println("dato valido");
                            else
                                System.out.println("Dato no valido. Ingrese un valor entre 0 y 50.");
                        } while (!validarTemperatura(temperatura, 50));

                        double turbidez;
                        do {
                            turbidez = leerNumero("Ingrese la turbidez del agua (NTU):");
                            if (validarTurbidez(turbidez, 1000))
                                System.out.println("dato valido");
                            else
                                System.out.println("Dato no valido. Ingrese un valor entre 0 y 1000.");
                        } while (!validarTurbidez(turbidez, 1000));

                        double lux;
                        do {
                            lux = leerNumero("Ingrese la iluminacion ambiental del sensor de luz (lux):");
                            if (validarIluminacion(lux, 100000))
                                System.out.println("dato valido");
                            else
                                System.out.println("Dato no valido. Ingrese un valor entre 0 y 100000 lux.");
                        } while (!validarIluminacion(lux, 100000));

                        int indice = conta;
                        conta++;

                        dato[indice] = nivel;
                        temperaturas[indice] = temperatura;
                        turbideces[indice] = turbidez;
                        iluminaciones[indice] = lux;

                        estados[indice] = clasificarNivel(nivel);
                        estadosTemp[indice] = clasificarTemperatura(temperatura);
                        estadosTurb[indice] = clasificarTurbidez(turbidez);
                        estadosLuz[indice] = clasificarIluminacion(lux);

                        double variacion = (conta == 1) ? 0 : nivel - dato[indice - 1];
                        alertas[indice] = false;
                        compuertas[indice] = "CERRADO";

                        if (estados[indice].equals("ALERTA") ||
                                estados[indice].equals("CRITICO")) {
                            compuertas[indice] = "ABIERTO";
                        }

                        mostrarEstado(nivel, estados[indice], compuertas[indice],
                                temperaturas[indice], estadosTemp[indice],
                                turbideces[indice], estadosTurb[indice],
                                iluminaciones[indice], estadosLuz[indice]);

                        if (estados[indice].equals("ALERTA") ||
                                estados[indice].equals("CRITICO") || variacion >= 20) {
                            alertas[indice] = true;
                            contadorAlertas++;
                            System.out.println("¡ALERTA PREVENTIVA! Se detecto una condicion de riesgo.");
                        }

                        System.out.println("Lectura registrada correctamente.");
                    } else {
                        System.out.println("El historial alcanzo su limite de 5 lecturas.");
                    }
                    break;

                case 2:
                    if (conta > 0) {
                        int indice = conta - 1;
                        mostrarEstado(dato[indice], estados[indice], compuertas[indice],
                                temperaturas[indice], estadosTemp[indice],
                                turbideces[indice], estadosTurb[indice],
                                iluminaciones[indice], estadosLuz[indice]);
                    } else {
                        System.out.println("Todavia no existen lecturas.");
                    }
                    break;

                case 3:
                    if (conta > 0) {
                        System.out.println("HISTORIAL DE LECTURAS");
                        for (int i = 0; i < conta; i++) {
                            System.out.println("Lectura " + (i + 1) + ": " + dato[i] +
                                    " cm - " + estados[i] + " - Compuerta: " + compuertas[i] +
                                    " - Temp: " + estadosTemp[i] + " (" + temperaturas[i] +
                                    " C) - Turbidez: " + estadosTurb[i] + " (" + turbideces[i] +
                                    " NTU) - Luz: " + estadosLuz[i] + " (" + iluminaciones[i] + " lux)");
                        }
                    } else {
                        System.out.println("No existen lecturas registradas.");
                    }
                    break;

                case 4:
                    if (conta >= 2) {
                        for (int i = 1; i < conta; i++) {
                            double variacion = dato[i] - dato[i - 1];
                            if (variacion >= 20)
                                System.out.println("Lectura " + (i + 1) +
                                        ": AUMENTO IMPORTANTE de " + variacion + " cm.");
                            else
                                System.out.println("Lectura " + (i + 1) +
                                        ": No existe un aumento importante.");
                        }
                    } else {
                        System.out.println("Se necesitan al menos dos lecturas.");
                    }
                    break;

                case 5:
                    if (conta > 0) {
                        System.out.println("ALERTAS GENERADAS");
                        for (int i = 0; i < conta; i++) {
                            if (alertas[i]) {
                                System.out.println("Lectura " + (i + 1) + ": " + dato[i] +
                                        " cm - " + estados[i] + " - Compuerta: " + compuertas[i] +
                                        " - Temp: " + estadosTemp[i] + " (" + temperaturas[i] +
                                        " C) - Turbidez: " + estadosTurb[i] + " (" + turbideces[i] +
                                        " NTU) - Luz: " + estadosLuz[i] + " (" + iluminaciones[i] + " lux)");
                            }
                        }
                        System.out.println("Total de alertas: " + contadorAlertas);
                    } else {
                        System.out.println("No existen lecturas registradas.");
                    }
                    break;

                case 6:
                    if (conta > 0) {
                        double maximo = dato[0], minimo = dato[0], suma = 0;
                        double maxTemp = temperaturas[0], minTemp = temperaturas[0], sumaTemp = 0;
                        double maxTurb = turbideces[0], minTurb = turbideces[0], sumaTurb = 0;

                        for (int i = 0; i < conta; i++) {
                            suma += dato[i];
                            sumaTemp += temperaturas[i];
                            sumaTurb += turbideces[i];

                            if (dato[i] > maximo) maximo = dato[i];
                            if (dato[i] < minimo) minimo = dato[i];
                            if (temperaturas[i] > maxTemp) maxTemp = temperaturas[i];
                            if (temperaturas[i] < minTemp) minTemp = temperaturas[i];
                            if (turbideces[i] > maxTurb) maxTurb = turbideces[i];
                            if (turbideces[i] < minTurb) minTurb = turbideces[i];
                        }

                        double promedio = calcularPromedio(suma, conta);
                        double promTemp = calcularPromedio(sumaTemp, conta);
                        double promTurb = calcularPromedio(sumaTurb, conta);

                        System.out.println("ESTADISTICAS DEL RIO");
                        System.out.println("Total de lecturas: " + conta);
                        System.out.println("Nivel maximo: " + maximo + " cm");
                        System.out.println("Nivel minimo: " + minimo + " cm");
                        System.out.println("Nivel promedio: " + promedio + " cm");
                        System.out.println("Temperatura maxima: " + maxTemp + " C");
                        System.out.println("Temperatura minima: " + minTemp + " C");
                        System.out.println("Temperatura promedio: " + clasificarTemperatura(promTemp) +
                                " (" + promTemp + " C)");
                        System.out.println("Turbidez maxima: " + maxTurb + " NTU");
                        System.out.println("Turbidez minima: " + minTurb + " NTU");
                        System.out.println("Turbidez promedio: " + clasificarTurbidez(promTurb) +
                                " (" + promTurb + " NTU)");
                        System.out.println("Total de alertas: " + contadorAlertas);
                    } else {
                        System.out.println("No existen datos para calcular estadisticas.");
                    }
                    break;

                case 7:
                    simulacion = false;
                    break;

                default:
                    System.out.println("Opcion incorrecta. Seleccione del 1 al 7.");
                    break;
            }
        }

        System.out.println("SIMULACION FINALIZADA.");
        entrada.close();
    }
}
