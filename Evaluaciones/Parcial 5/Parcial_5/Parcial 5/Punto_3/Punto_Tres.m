% Limpieza de variables
clc;
clear;
close all;

% Datos de ejemplo
data_struct(1).Nombre = 'Jorge';
data_struct(1).Anios = 15;
data_struct(1).Sexo = 'M';
data_struct(1).Ventas = [366, 173, 970, 495, 411];

data_struct(2).Nombre = 'Ana';
data_struct(2).Anios = 18;
data_struct(2).Sexo = 'F';
data_struct(2).Ventas = [997, 761, 328, 635, 987];

data_struct(3).Nombre = 'Sara';
data_struct(3).Anios = 21;
data_struct(3).Sexo = 'F';
data_struct(3).Ventas = [108, 126, 642, 298, 904];

function Punto_3(data_struct)
    % Crear una celda con los datos de la estructura, todo como celdas
    nombres = {data_struct.Nombre};  % Convertimos a celda
    anios = num2cell([data_struct.Anios]);  % Convertimos a celda numérica
    generos = {data_struct.Sexo};  % Convertimos a celda
    ventas = {data_struct.Ventas};  % Convertimos a celda numérica de ventas
    
    % Definir los encabezados para el archivo Excel
    num_filas = length(nombres);
    datos_exportar = cell(num_filas + 1, 8);  % Preasignación de tamaño (incluye encabezado)
    
    % Rellenar encabezados
    datos_exportar(1, :) = {'Nombre', 'Anios', 'Sexo', 'Ventas Semana 1', ...
                            'Ventas Semana 2', 'Ventas Semana 3', ...
                            'Ventas Semana 4', 'Ventas Semana 5'};
    
    % Concatenar cada fila de datos de forma ordenada
    for i = 1:num_filas
        datos_exportar(i + 1, :) = [nombres(i), anios(i), generos(i), num2cell(ventas{i})];
    end

    % Escribir datos en una hoja de Excel (Hoja 1)
    filename = 'Punto_3.xlsx';
    sheetname = 'Hoja1';
    writecell(datos_exportar, filename, 'Sheet', sheetname);

    disp(['Datos exportados a ', filename, ' en la hoja ', sheetname, '.']);
end

function contarEdadesMayoresA18(data_struct)
    % Inicialización de variables
    contador = 0;
    nombres_mayores = {};

    % Recorrer la estructura de datos
    for i = 1:length(data_struct)
        if data_struct(i).Anios > 18
            contador = contador + 1;
            nombres_mayores{end+1} = data_struct(i).Nombre;
        end
    end

    % Mostrar los resultados
    fprintf('Número de personas con edad mayor a 18: %d\n', contador);
    fprintf('Nombres de las personas mayores de 18 años:\n');
    disp(nombres_mayores);
end

function promedio = calcularPromedioEdades(data_struct)
    % Sumar todas las edades
    suma_edades = 0;

    for i = 1:length(data_struct)
        suma_edades = suma_edades + data_struct(i).Anios;
    end

    % Calcular el promedio
    promedio = suma_edades / length(data_struct);

    % Mostrar el resultado
    fprintf('El promedio de las edades es: %.2f\n', promedio);
end

function trabajadorMaxPromedio = calcularPromedioVentas(data_struct)
    % Inicialización de variables
    max_promedio = -inf;  % Valor inicial bajo
    trabajadorMaxPromedio = '';

    % Recorrer la estructura para calcular promedios
    for i = 1:length(data_struct)
        promedio_ventas = mean(data_struct(i).Ventas);
        fprintf('El promedio de ventas de %s es: %.2f\n', data_struct(i).Nombre, promedio_ventas);

        % Comparar con el máximo actual
        if promedio_ventas > max_promedio
            max_promedio = promedio_ventas;
            trabajadorMaxPromedio = data_struct(i).Nombre;
        end
    end

    % Mostrar el trabajador con el promedio más alto
    msgbox(['El trabajador con el promedio de ventas más alto es: ', trabajadorMaxPromedio]);
end

function mostrarMaxMinVentas(data_struct)
    % Inicialización de variables
    nombres = {data_struct.Nombre};
    max_ventas = [];
    min_ventas = [];

    % Recorrer la estructura de datos
    for i = 1:length(data_struct)
        max_ventas(end+1) = max(data_struct(i).Ventas);
        min_ventas(end+1) = min(data_struct(i).Ventas);

        % Mostrar valores por pantalla
        fprintf('Para %s, la venta máxima fue: %d y la mínima fue: %d\n', ...
                data_struct(i).Nombre, max_ventas(end), min_ventas(end));
    end

    % Crear el diagrama de barras
    figure;
    bar(categorical(nombres), [max_ventas' min_ventas'], 'grouped');
    title('Venta Máxima y Mínima por Vendedor');
    xlabel('Vendedores');
    ylabel('Valor de Ventas');
    legend('Venta Máxima', 'Venta Mínima');
end

function diasVentasPorEncimaPromedio(data_struct)
    % Calcular los promedios de ventas
    max_promedio = -inf;
    trabajadorMaxPromedio = '';
    ventas_trabajador = [];
    
    % Encontrar el trabajador con el promedio más alto
    for i = 1:length(data_struct)
        promedio_ventas = mean(data_struct(i).Ventas);
        
        if promedio_ventas > max_promedio
            max_promedio = promedio_ventas;
            trabajadorMaxPromedio = data_struct(i).Nombre;
            ventas_trabajador = data_struct(i).Ventas;
        end
    end
    
    % Mostrar los días con ventas por encima del promedio
    fprintf('Días con ventas por encima del promedio para %s:\n', trabajadorMaxPromedio);
    dias_por_encima = find(ventas_trabajador > max_promedio);
    disp(dias_por_encima);

    % Graficar los resultados
    figure;
    plot(1:length(ventas_trabajador), ventas_trabajador, '-o');
    hold on;
    plot(dias_por_encima, ventas_trabajador(dias_por_encima), 'ro', 'MarkerSize', 10);
    title(['Días con Ventas por Encima del Promedio - ', trabajadorMaxPromedio]);
    xlabel('Día');
    ylabel('Ventas (USD)');
    legend('Ventas', 'Por encima del promedio');
    hold off;
end

% Ejecutar funciones
contarEdadesMayoresA18(data_struct);
promedio = calcularPromedioEdades(data_struct);
trabajadorMaxPromedio = calcularPromedioVentas(data_struct);
mostrarMaxMinVentas(data_struct);
diasVentasPorEncimaPromedio(data_struct);
