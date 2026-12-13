clear;
clc;

% Points initiaux
x0 = [150; -130];

%% Fonction (a)
f = @(x) x(1)^2 + 6*x(1)*x(2) + ...
    25*x(2)^2 - 12*x(1) - 2*x(2) - 6;

gradf = @(x) [
    2*x(1)+6*x(2)-12;
    6*x(1)+50*x(2)-2
];



fprintf('\n--- Fonction (a) ---\n');
%% arjimo
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Arjimo\n');
fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);
%% quadratique
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf,"quadratique");
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf,"quadratique");
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Explicite\n');
fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);



%% Fonction (b)
f = @(x) 100*(x(2)-x(1)^2)^2 + (1-x(1))^2;

gradf = @(x) [
    -400*(x(2)-x(1)^2)*x(1) - 2*(1-x(1));
    200*(x(2)-x(1)^2)
];

%% SDM
fprintf('\n--- Fonction (b) ---\n');
%% arjimo
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Arjimo\n');
fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);
%% rosenbrock
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf,"rosenbrock");
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf,"rosenbrock");
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Explicite\n');
fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);


%% Fonction (d)

f = @(x) DENNI(x);
gradf = @(x) gradDENNI(x);
fprintf('\n--- Fonction (d)-2D ---\n');
%% arjimo
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Arjimo\n');
fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);
%% Denni
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf,"denni");
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf,"denni");
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Explicite\n');
fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);


%% Fonction (d) 10d

x0 = [150; -130; 300; 500; 800; 150; -130; 300; 500; 800];

f = @(x) DENNI(x);
gradf = @(x) gradDENNI(x);

tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;

fSD = f(xSD);
fCG = f(xCG);

fprintf('\n--- Fonction (d)-10D ---\n');
%% arjimo
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Arjimo\n');
fprintf('SDM : x = [%f %f %f %f %f %f %f %f %f %f],\n f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n\n', ...
    xSD(1),xSD(2),xSD(3),xSD(4),xSD(5),xSD(6),xSD(7),xSD(8),xSD(9),xSD(10),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f %f %f %f %f %f %f %f %f],\n f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),xCG(3),xCG(4),xCG(5),xCG(6),xCG(7),xCG(8),xCG(9),xCG(10),fCG,itCG,real_tol_CG,temps_cgm);

%% Denni
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf,"denni");
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf,"denni");
temps_cgm = toc;
fSD = f(xSD);
fCG = f(xCG);
fprintf('---> Explicite\n');
fprintf('SDM : x = [%f %f %f %f %f %f %f %f %f %f],\n f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n\n', ...
    xSD(1),xSD(2),xSD(3),xSD(4),xSD(5),xSD(6),xSD(7),xSD(8),xSD(9),xSD(10),fSD,itSD,real_tol, temps_sdm);
fprintf('CGM : x = [%f %f %f %f %f %f %f %f %f %f],\n f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),xCG(3),xCG(4),xCG(5),xCG(6),xCG(7),xCG(8),xCG(9),xCG(10),fCG,itCG,real_tol_CG,temps_cgm);



