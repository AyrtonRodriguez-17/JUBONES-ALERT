Funcion valido <- ValidarNivel(nivel, maximo)
    Definir valido Como Logico
    valido <- nivel >= 0 Y nivel <= maximo
FinFuncion

Funcion estado <- ClasificarNivel(nivel)
    Definir estado Como Cadena
	
    Si nivel < 50 Entonces
        estado <- "NORMAL"
    SiNo
        Si nivel < 100 Entonces
            estado <- "PRECAUCION"
        SiNo
            Si nivel < 150 Entonces
                estado <- "ALERTA"
            SiNo
                estado <- "CRITICO"
            FinSi
        FinSi
    FinSi
FinFuncion

Funcion valido <- ValidarTemperatura(temp, maximo)
    Definir valido Como Logico
    valido <- temp >= 0 Y temp <= maximo
FinFuncion

Funcion estado <- ClasificarTemperatura(temp)
    Definir estado Como Cadena
	
    Si temp < 15 Entonces
        estado <- "FRIA"
    SiNo
        Si temp < 28 Entonces
            estado <- "TEMPLADA"
        SiNo
            Si temp < 35 Entonces
                estado <- "CALIDA"
            SiNo
                estado <- "MUY ALTA"
            FinSi
        FinSi
    FinSi
FinFuncion

Funcion valido <- ValidarTurbidez(turb, maximo)
    Definir valido Como Logico
    valido <- turb >= 0 Y turb <= maximo
FinFuncion

Funcion valido <- ValidarIluminacion(lux, maximo)
    Definir valido Como Logico
    valido <- lux >= 0 Y lux <= maximo
FinFuncion

Funcion estado <- ClasificarIluminacion(lux)
    Definir estado Como Cadena
    // Menos de 1000 lux = NOCHE; 1000 lux o mas = DIA.
    Si lux < 1000 Entonces
        estado <- "NOCHE"
    SiNo
        estado <- "DIA"
    FinSi
FinFuncion

Funcion estado <- ClasificarTurbidez(turb)
    Definir estado Como Cadena
	
    Si turb < 25 Entonces
        estado <- "CLARA"
    SiNo
        Si turb < 100 Entonces
            estado <- "MODERADA"
        SiNo
            Si turb < 500 Entonces
                estado <- "TURBIA"
            SiNo
                estado <- "MUY TURBIA"
            FinSi
        FinSi
    FinSi
FinFuncion

Funcion promedio <- CalcularPromedio(suma, cantidad)
    Definir promedio Como Real
	
    Si cantidad > 0 Entonces
        promedio <- suma / cantidad
    SiNo
        promedio <- 0
    FinSi
FinFuncion

SubProceso MostrarMenu(s)
    Escribir "========== MONITOREO DEL RIO JUBONES =========="
    Escribir "1. Registrar lectura del nivel del rio"
    Escribir "2. Consultar estado actual del rio"
    Escribir "3. Consultar historial de niveles"
    Escribir "4. Identificar aumentos importantes"
    Escribir "5. Consultar alertas generadas"
    Escribir "6. Mostrar estadisticas y evolucion"
    Escribir "7. Finalizar programa"
    Escribir "==============================================="
FinSubProceso

SubProceso MostrarEstado(nivel, estado, compuerta, temp, estadoTemp, turb, estadoTurb, lux, estadoLuz)
    Escribir "ESTADO ACTUAL DEL RIO"
    Escribir "Nivel del agua: ", nivel, " cm"
    Escribir "Estado actual: ", estado
    Escribir "Estado de la compuerta: ", compuerta
    Escribir "Temperatura del agua: ", estadoTemp, " (", temp, " C)"
    Escribir "Turbidez del agua: ", estadoTurb, " (", turb, " NTU)"
    Escribir "Iluminacion ambiental: ", lux, " lux - ", estadoLuz
FinSubProceso

Algoritmo SimulacionMonitoreoRioJubones
	
    Definir dato, i, conta, num Como Entero
    Definir maximo, minimo, nivel, variacion, temperatura, turbidez, lux Como Real
    Definir temperaturas, turbideces, iluminaciones Como Real
    Definir suma, promedio Como Real
    Definir maxTemp, minTemp, sumaTemp, promTemp Como Real
    Definir maxTurb, minTurb, sumaTurb, promTurb Como Real
    Definir contadorAlertas Como Entero
    Definir estadoActual, estadoTemp, estadoTurb, estadoLuz Como Cadena
    Definir estados, estadosTemp, estadosTurb, estadosLuz Como Cadena
    Definir alertas Como Logico
    Definir compuertas Como Cadena
    Definir simulacion Como Logico
	
    Dimension dato[5]
    Dimension estados[5]
    Dimension alertas[5]
    Dimension compuertas[5]
    Dimension temperaturas[5]
    Dimension turbideces[5]
    Dimension estadosTemp[5]
    Dimension estadosTurb[5]
    Dimension iluminaciones[5]
    Dimension estadosLuz[5]
	
    conta <- 0
    contadorAlertas <- 0
    simulacion <- Verdadero
	
    Mientras simulacion = Verdadero Hacer
		
        MostrarMenu(s)
        Escribir "Seleccione una opcion:"
        Leer num
		
        Segun num Hacer
			
            1:
                Si conta < 5 Entonces
					
                    Repetir
                        Escribir "Ingrese el nivel del rio en centimetros:"
                        Leer nivel
						Si ValidarNivel(nivel, 200) Entonces
							Escribir "dato valido" 
						SiNo
							Escribir "Dato no valido. Ingrese un valor entre 0 y 200."
                        FinSi
						
                    Hasta Que ValidarNivel(nivel, 200)
					
                    Repetir
                        Escribir "Ingrese la temperatura del agua (C):"
                        Leer temperatura
                        Si ValidarTemperatura(temperatura, 50) Entonces
                            Escribir "dato valido"
                        SiNo
                            Escribir "Dato no valido. Ingrese un valor entre 0 y 50."
                        FinSi
                    Hasta Que ValidarTemperatura(temperatura, 50)
					
                    Repetir
                        Escribir "Ingrese la turbidez del agua (NTU):"
                        Leer turbidez
                        Si ValidarTurbidez(turbidez, 1000) Entonces
                            Escribir "dato valido"
                        SiNo
                            Escribir "Dato no valido. Ingrese un valor entre 0 y 1000."
                        FinSi
                    Hasta Que ValidarTurbidez(turbidez, 1000)
					
                    Repetir
						
                        Escribir "Ingrese la iluminacion ambiental del sensor de luz (lux):"
						
                        Leer lux
						
                        Si ValidarIluminacion(lux, 100000) Entonces
							
                            Escribir "dato valido"
							
                        SiNo
							
                            Escribir "Dato no valido. Ingrese un valor entre 0 y 100000 lux."
							
                        FinSi
						
                    Hasta Que ValidarIluminacion(lux, 100000)
					
					
                    conta <- conta + 1
					
                    dato[conta] <- nivel
                    temperaturas[conta] <- temperatura
                    turbideces[conta] <- turbidez
                    iluminaciones[conta] <- lux
                    estadoLuz <- ClasificarIluminacion(lux)
                    estadosLuz[conta] <- estadoLuz
                    estadoActual <- ClasificarNivel(nivel)
                    estados[conta] <- estadoActual
                    estadoTemp <- ClasificarTemperatura(temperatura)
                    estadosTemp[conta] <- estadoTemp
                    estadoTurb <- ClasificarTurbidez(turbidez)
                    estadosTurb[conta] <- estadoTurb
					
                    Si conta = 1 Entonces
                        variacion <- 0
                    SiNo
                        variacion <- nivel - dato[conta - 1]
                    FinSi
					
                    alertas[conta] <- Falso
                    compuertas[conta] <- "CERRADO"
					
                    Si estadoActual = "ALERTA" O estadoActual = "CRITICO" Entonces
                        compuertas[conta] <- "ABIERTO"
                    FinSi
					
                    MostrarEstado(nivel, estadoActual, compuertas[conta], temperaturas[conta], estadosTemp[conta], turbideces[conta], estadosTurb[conta], iluminaciones[conta], estadosLuz[conta])
					
                    Si estadoActual = "ALERTA" O estadoActual = "CRITICO" O variacion >= 20 Entonces
                        alertas[conta] <- Verdadero
                        contadorAlertas <- contadorAlertas + 1
                        Escribir "¡ALERTA PREVENTIVA! Se detecto una condicion de riesgo."
                    FinSi
					
                    Escribir "Lectura registrada correctamente."
					
                SiNo
                    Escribir "El historial alcanzo su limite de 5 lecturas."
                FinSi
				
            2:
                Si conta > 0 Entonces
                    MostrarEstado(dato[conta], estados[conta], compuertas[conta], temperaturas[conta], estadosTemp[conta], turbideces[conta], estadosTurb[conta], iluminaciones[conta], estadosLuz[conta])
                SiNo
                    Escribir "Todavia no existen lecturas."
                FinSi
				
            3:
                Si conta > 0 Entonces
                    Escribir "HISTORIAL DE LECTURAS"
					
                    Para i <- 1 Hasta conta Hacer
                        Escribir "Lectura ", i, ": ", dato[i], " cm - ", estados[i], " - Compuerta: ", compuertas[i], " - Temp: ", estadosTemp[i], " (", temperaturas[i], " C) - Turbidez: ", estadosTurb[i], " (", turbideces[i], " NTU) - Luz: ", estadosLuz[i], " (", iluminaciones[i], " lux)"
                    FinPara
                SiNo
                    Escribir "No existen lecturas registradas."
                FinSi
				
            4:
                Si conta >= 2 Entonces
                    Para i <- 2 Hasta conta Hacer
                        variacion <- dato[i] - dato[i-1]
						
                        Si variacion >= 20 Entonces
                            Escribir "Lectura ", i, ": AUMENTO IMPORTANTE de ", variacion, " cm."
                        SiNo
                            Escribir "Lectura ", i, ": No existe un aumento importante."
                        FinSi
                    FinPara
                SiNo
                    Escribir "Se necesitan al menos dos lecturas."
                FinSi
				
            5:
                Si conta > 0 Entonces
                    Escribir "ALERTAS GENERADAS"
					
                    Para i <- 1 Hasta conta Hacer
                        Si alertas[i] = Verdadero Entonces
                            Escribir "Lectura ", i, ": ", dato[i], " cm - ", estados[i], " - Compuerta: ", compuertas[i], " - Temp: ", estadosTemp[i], " (", temperaturas[i], " C) - Turbidez: ", estadosTurb[i], " (", turbideces[i], " NTU) - Luz: ", estadosLuz[i], " (", iluminaciones[i], " lux)"
                        FinSi
                    FinPara
					
                    Escribir "Total de alertas: ", contadorAlertas
                SiNo
                    Escribir "No existen lecturas registradas."
                FinSi
				
            6:
                Si conta > 0 Entonces
                    maximo <- dato[1]
                    minimo <- dato[1]
                    suma <- 0
                    maxTemp <- temperaturas[1]
                    minTemp <- temperaturas[1]
                    sumaTemp <- 0
                    maxTurb <- turbideces[1]
                    minTurb <- turbideces[1]
                    sumaTurb <- 0
					
                    Para i <- 1 Hasta conta Hacer
                        suma <- suma + dato[i]
                        sumaTemp <- sumaTemp + temperaturas[i]
                        sumaTurb <- sumaTurb + turbideces[i]
						
                        Si dato[i] > maximo Entonces
                            maximo <- dato[i]
                        FinSi
						
                        Si dato[i] < minimo Entonces
                            minimo <- dato[i]
                        FinSi
						
                        Si temperaturas[i] > maxTemp Entonces
                            maxTemp <- temperaturas[i]
                        FinSi
						
                        Si temperaturas[i] < minTemp Entonces
                            minTemp <- temperaturas[i]
                        FinSi
						
                        Si turbideces[i] > maxTurb Entonces
                            maxTurb <- turbideces[i]
                        FinSi
						
                        Si turbideces[i] < minTurb Entonces
                            minTurb <- turbideces[i]
                        FinSi
                    FinPara
					
                    promedio <- CalcularPromedio(suma, conta)
                    promTemp <- CalcularPromedio(sumaTemp, conta)
                    promTurb <- CalcularPromedio(sumaTurb, conta)
					
                    Escribir "ESTADISTICAS DEL RIO"
                    Escribir "Total de lecturas: ", conta
                    Escribir "Nivel maximo: ", maximo, " cm"
                    Escribir "Nivel minimo: ", minimo, " cm"
                    Escribir "Nivel promedio: ", promedio, " cm"
                    Escribir "Temperatura maxima: ", maxTemp, " C"
                    Escribir "Temperatura minima: ", minTemp, " C"
                    Escribir "Temperatura promedio: ", ClasificarTemperatura(promTemp), " (", promTemp, " C)"
                    Escribir "Turbidez maxima: ", maxTurb, " NTU"
                    Escribir "Turbidez minima: ", minTurb, " NTU"
                    Escribir "Turbidez promedio: ", ClasificarTurbidez(promTurb), " (", promTurb, " NTU)"
                    Escribir "Total de alertas: ", contadorAlertas
                SiNo
                    Escribir "No existen datos para calcular estadisticas."
                FinSi
				
            7:
                simulacion <- Falso
				
            De Otro Modo:
                Escribir "Opcion incorrecta. Seleccione del 1 al 7."
				
        FinSegun
		
    FinMientras
	
    Escribir "SIMULACION FINALIZADA."
	
FinAlgoritmo