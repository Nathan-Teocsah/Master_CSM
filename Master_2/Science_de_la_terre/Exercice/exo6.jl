tmin = 0
tmax = 30*24*3600 

k_0 = 0.0001;

# Température
Tmax = 800
sigma = 100;

xmin = -250
xmax = 250
ymin = xmin
ymax = xmax

xmin_kappa = 50
xmax_kappa = 175
ymin_kappa = xmin_kappa
ymax_kappa = xmax_kappa

Nx = 100
Ny = 100
Nt = 200

dt = (tmax-tmin)/Nt
dx = (xmax-xmin)/(Nx-1)
dy = (ymax-ymin)/(Ny-1)

N = Nx*Ny

t = collect(tmin:dt:tmax)
x = collect(range(xmin,xmax,length=Nx))
y = collect(range(ymin,ymax,length=Ny))

kx = zeros(length(x),length(y))
ky = zeros(length(x),length(y))
rho = ones(length(x),length(y))
Cp = ones(length(x),length(y))


# Remplissage de T0 
function ind(k)
    global Nx;
    i = (k-1)%Nx+1;
    j = round(Int,(k-i+1)/Nx)+1;
    return (i,j);
end

function num(i,j)
    global Nx;
    return (i-1)+(j-1)*Nx+1;
end

T0 = zeros(N)

for i=1:1:Nx
    for j=1:1:Ny
        local k = num(i,j)
        local x = i*dx + xmin;
        local y = j*dy + ymin;
        T0[k] = Tmax*exp(-(x^2+y^2)/sigma^2);
    end
end


#remplissage de kappa et alpha
alpha = zeros(Nx,Ny)

for i=1:1:Nx
    for j=1:1:Ny
        alpha[i,j] = dt/(rho[i,j]*Cp[i,j])
        kx[i,j] = k_0
        ky[i,j] = k_0
    end
end

#diag 1
Ia=Float64[]
Ja=Float64[]
A = Float64[]

Ib=Float64[]
Jb=Float64[]
B = Float64[]
Ic=Float64[]
Jc=Float64[]
C = Float64[]

Id=Float64[]
Jd=Float64[]
D = Float64[]
Ie=Float64[]
Je=Float64[]
E = Float64[]
for k in 1:N
    (i,j) = ind(k)
    push!(Ia,k)
    push!(Ja,k)
    if (i==1) || (i==Nx) || (j==1) || (j==Ny)
        push!(A,1)
        continue
    end
    
    a = 1+alpha[i,j]*((kx[i,j]+kx[i-1,j])/dx^2 + (ky[i,j]+ky[i,j-1])/dy^2)
    push!(A,a)

    local k1 = num(i+1,j)
    push!(Ib,k)
    push!(Jb,k1)
    b = -alpha[i,j]*kx[i,j]/dx^2
    push!(B,b)

    local k2 = num(i-1,j)
    push!(Ic,k)
    push!(Jc,k2)
    c = -alpha[i,j]*kx[i-1,j]/dx^2
    push!(C,c)

    local k3 = num(i,j+1)
    push!(Id,k)
    push!(Jd,k3)
    d = -alpha[i,j]*ky[i,j]/dy^2
    push!(D,d)

    local k4 = num(i,j-1)
    push!(Ie,k)
    push!(Je,k4)
    e = -alpha[i,j]*ky[i,j-1]/dy^2
    push!(E,e)
end

I = Ia
J = Ja
M = A

append!(I,Ib)
append!(J,Jb)
append!(M,B)

append!(I,Ic)
append!(J,Jc)
append!(M,C)

append!(I,Id)
append!(J,Jd)
append!(M,D)

append!(I,Ie)
append!(J,Je)
append!(M,E)

using SparseArrays

S = sparse(I,J,M)
T = zeros(length(t),N)
T[1,1:end] = T0 
for i in 2:length(t)
    T[i,1:end] = S\T[i-1,1:end]
end

using Plots

t = tmax;

Temp = zeros(Nx,Ny);
Temp_exacte = zeros(Nx,Ny);
Temp0_exacte = zeros(Nx,Ny);
ind_t = round(Int,(t-tmin)/dt)+1;
denominateur2 = 1+4*t*k_0/sigma^2;
denominateur1 = sigma^2+4*t*k_0;
for k in 1:N
    (i,j) = ind(k);
    Temp[i,j] = T[ind_t,k]
    local x = xmin+i*dx;
    local y = ymin+j*dy;
    Temp_exacte[i,j] = Tmax*exp(-(x^2+y^2)/denominateur1)/denominateur2;
    Temp0_exacte[i,j] = T0[k];
end

print("Succès !")
print("\nAffichage de la température à : ",t/(24*3600)," jours.\n")

heatmap(
    x ,
    y ,
    Temp-Temp_exacte,
    xlabel = "Distance (m)",
    ylabel = "Distance (m)",
    title = "Heat diffusion",
    colorbar_title = "T_implicite-T_exacte"
)
