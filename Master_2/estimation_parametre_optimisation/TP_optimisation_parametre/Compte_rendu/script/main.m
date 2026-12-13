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

%% SDM
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;

fSD = f(xSD);
fCG = f(xCG);

fprintf('\n--- Fonction (a) ---\n');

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
tic;
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
temps_sdm = toc;
tic;
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);
temps_cgm = toc;

fSD = f(xSD);
fCG = f(xCG);

fprintf('\n--- Fonction (a) ---\n');

fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);


fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);


%% Fonction (d)

%% SDM

n = 10;
x0 = 2*ones(n,1);

prec = 1e-8;
itermax = 10000;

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

fprintf('\n--- Fonction (a) ---\n');

fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol, temps_sdm);


fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f, temps = %.6f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG,temps_cgm);
