kappa = 1e-6;
w = 50; # largeur du "dyke"

tmin = 0
tmax = 200*365.25*24*3600 

xmin = -50
xmax = 50

Tmagma = 1200
Trock = 300

CFL = 0.4
dt = 7*24*3600
dx = sqrt(kappa*dt/CFL)

t = collect(tmin:dt:tmax)
x = collect(xmin:dx:xmax)
print(length(t))

T = zeros(length(t), length(x))

xdebut = (xmax-xmin-w)/2 + xmin
xfin = xdebut + w

n_min = round(Int, (xdebut-xmin)/dx)
n_max = round(Int, (xfin-xmin)/dx)

T[1,n_min:n_max] .= Tmagma
T[1,1:n_min-1] .= Trock
T[1,n_max+1:end] .= Trock

function New_f(fm1, f, fp1)
    global kappa, dt, dx
    return f + kappa*dt*(fp1 - 2*f + fm1)/(dx^2)
end

n = length(x)

for i in 2:length(t)
    T[i,1] = T[i-1,1]
    T[i,end] = T[i-1,end]
    T[i,2:n-1] .= New_f.(
        T[i-1,1:n-2],
        T[i-1,2:n-1],
        T[i-1,3:n]
    )
end

#Implicite
T0 = zeros(length(x))

xdebut = (xmax-xmin-w)/2 + xmin
xfin = xdebut + w

n_min = round(Int, (xdebut-xmin)/dx)
n_max = round(Int, (xfin-xmin)/dx)

T0[n_min:n_max] .= Tmagma
T0[1:n_min-1] .= Trock
T0[n_max+1:end] .= Trock


I = collect(2:1:length(x))
J = collect(1:1:length(x)-1)
SD = zeros(length(x)-1)
SD.=-CFL
SD0 = copy(SD)

SD0[1] = 0
SD[end] = 0

append!(I,collect(1:1:length(x)))
append!(J,collect(1:1:length(x)))
D = ones(length(x))
D[2:end-1].=1+2*CFL
append!(SD,D)

append!(I,collect(1:1:length(x)-1))
append!(J,collect(2:1:length(x)))
append!(SD,SD0)

using SparseArrays

S = sparse(I,J,SD)
T_implicite = zeros(length(t),length(x))
T_implicite[1,1:end] = T0 
for i in 2:length(t)
    T[i,1:end] = S\T_implicite[i-1,1:end]
end

using Plots

heatmap(
    x ,
    t ./ (24*3600),
    T-T_implicite,
    xlabel = "Distance (m)",
    ylabel = "Time (days)",
    title = "Heat diffusion - Explicite vs implicite",
    colorbar_title = "T_explicite-T_implicite"
)

#=
plot(
    x,
    T[end,1:end]-T_implicite[end,1:end],
    xlabel = "Distance (m)",
    ylabel = "Température",
    title = "Heat dffusion"
)
    =#
