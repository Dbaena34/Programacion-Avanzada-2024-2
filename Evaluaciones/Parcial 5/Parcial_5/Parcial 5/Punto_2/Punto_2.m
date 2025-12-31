clc
clear
close all

% Cargar datos desde el archivo Excel
datos = readcell('data_parcial.xlsx');

% Convertir datos a estructura
headers = {'cedula', 'edad', 'genero', 'num_hijos', 'estado_civil'};
data_struct = cell2struct(datos(2:end,:), headers, 2);

% Ejecutar funciones para cada literal
empleado_cedula = 11523876; % Ejemplo de cedula para busqueda
empleado_encontrado = buscarEmpleadoPorCedula(data_struct, empleado_cedula);
empleados_ordenados = ordenarEmpleadosPorCedula(data_struct);
empleado_mayor = filtrarEmpleadoMasViejo(data_struct);
promedio_hijos = calcularPromedioHijos(data_struct);
porcentaje_hombres_casados = calcularPorcentajeHombresCasados(data_struct);
[datos_hombres, datos_mujeres] = separarHombresYMujeres(data_struct);

% Guardar resultados en una nueva hoja de Excel
datos_a_excel = [{'Cédula', 'Edad', 'Género', 'Num Hijos', 'Estado Civil'}; ...
                 {empleados_ordenados.cedula}', {empleados_ordenados.edad}', ...
                 {empleados_ordenados.genero}', {empleados_ordenados.num_hijos}', ...
                 {empleados_ordenados.estado_civil}'];
writecell(datos_a_excel, 'data_parcial.xlsx', 'Sheet', 2, 'Range', 'A1');

resultados_adicionales = [{'Edad del empleado más viejo', 'Promedio de hijos', ...
                           'Porcentaje de hombres casados'}; ...
                          {empleado_mayor.edad}, promedio_hijos, ...
                          porcentaje_hombres_casados];
writecell(resultados_adicionales, 'data_parcial.xlsx', 'Sheet', 2, 'Range', 'G1');

% Definición de funciones
function empleado = buscarEmpleadoPorCedula(data_struct)
    % Pedir al usuario que ingrese el número de cédula
    cedula_buscar = input('Ingrese el número de cédula para buscar: ');
    
    % Buscar un empleado por su cédula
    idx = find([data_struct.cedula] == cedula_buscar);
    
    if ~isempty(idx) % ~isempty(idx): Evalúa a true si idx no está vacío
        empleado = data_struct(idx);
        disp('Empleado encontrado:');
        disp(empleado);
    else
        empleado = [];
        disp('Empleado no encontrado.');
    end
end


function empleados_ordenados = ordenarEmpleadosPorCedula(data_struct)
    % Ordenar empleados de manera ascendente según el número de cédula
    [~, order] = sort([data_struct.cedula]);
    empleados_ordenados = data_struct(order);
end

function empleado_mayor = filtrarEmpleadoMasViejo(data_struct)
    % Filtrar el empleado mas viejo
    [~, idx] = max([data_struct.edad]);
    empleado_mayor = data_struct(idx);
end

function promedio = calcularPromedioHijos(data_struct)
    % Calcular el promedio de numero de hijos
    promedio = mean([data_struct.num_hijos]);
end

function porcentaje = calcularPorcentajeHombresCasados(data_struct)
    % Calcular el porcentaje de hombres casados
    hombres = data_struct([data_struct.genero] == 'M');
    casados = sum([hombres.estado_civil] == 'C');
    porcentaje = (casados / length(hombres)) * 100;
end

function [datos_hombres, datos_mujeres] = separarHombresYMujeres(data_struct)
    % Separar los datos de hombres y mujeres en estructuras diferentes
    % Convertir los generos a mayusculas para que la comparación sea insensible a mayúsculas/min
    generos_upper = upper([data_struct.genero]);
    
    % Separar los datos
    datos_hombres = data_struct(generos_upper == 'M');
    datos_mujeres = data_struct(generos_upper == 'F');
end




