# Advection - diffusion - production d'un polluant (2D)
#
#   ∂c/∂t + u ∂c/∂x + v ∂c/∂y = D (∂²c/∂x² + ∂²c/∂y²) + P(x,y) - k c
#
# Schéma : upwind d'ordre 1 (advection, sensible au signe de u et v),
#          différences centrées (diffusion), Euler explicite en temps.
# CL : c = 0 en entrée (x = 0), gradient nul sur les 3 autres bords
#      (sortie à droite, bords haut/bas ouverts).
#
# Les champs de vitesse U[i,j] et V[i,j] sont des matrices : on peut donc
# remplacer le champ uniforme par n'importe quel écoulement (si possible
# à divergence nulle, puisque l'équation est écrite sous la forme u·∇c).

using Plots

# ---------- Paramètres physiques ----------
Lx, Ly = 10.0, 4.0     # dimensions du domaine [m]
D  = 0              # coefficient de diffusion [m²/s]
k  = 0.1               # taux de dégradation [1/s]
P0 = 1.0               # intensité de la source [unité de c / s]
xs, ys = 2.0, 2.0      # position de la source [m]
σ  = 0.3               # largeur de la source [m]
T  = 12.0              # durée de simulation [s]

# ---------- Discrétisation ----------
Nx, Ny = 200, 80
x  = range(0, Lx, length = Nx)
y  = range(0, Ly, length = Ny)
dx = step(x)
dy = step(y)

# Champ de vitesse (ici uniforme, avec une légère composante transverse)
U = fill(1.0, Nx, Ny)
V = fill(0.2, Nx, Ny)

# Terme de production : source gaussienne localisée
P = [P0 * exp(-((xi - xs)^2 + (yj - ys)^2) / (2σ^2)) for xi in x, yj in y]

# Pas de temps (condition de stabilité de l'explicite)
umax = maximum(abs, U)
vmax = maximum(abs, V)
dt = 0.9 / (umax/dx + vmax/dy + 2D/dx^2 + 2D/dy^2 + k)
nsteps = ceil(Int, T / dt)
dt = T / nsteps

# ---------- Un pas de temps ----------
function step!(cn, c, U, V, P, D, k, dx, dy, dt)
    Nx, Ny = size(c)
    @inbounds for j in 2:Ny-1, i in 2:Nx-1
        u = U[i, j]
        v = V[i, j]
        # upwind : on regarde du côté d'où vient l'écoulement
        dcdx = u > 0 ? (c[i, j] - c[i-1, j]) / dx : (c[i+1, j] - c[i, j]) / dx
        dcdy = v > 0 ? (c[i, j] - c[i, j-1]) / dy : (c[i, j+1] - c[i, j]) / dy
        lap  = (c[i+1, j] - 2c[i, j] + c[i-1, j]) / dx^2 +
               (c[i, j+1] - 2c[i, j] + c[i, j-1]) / dy^2
        cn[i, j] = c[i, j] + dt * (-u*dcdx - v*dcdy + D*lap + P[i, j] - k*c[i, j])
    end
    # Conditions aux limites (bords haut/bas d'abord, puis entrée/sortie)
    @views begin
        cn[:, 1]  .= cn[:, 2]
        cn[:, Ny] .= cn[:, Ny-1]
        cn[Nx, :] .= cn[Nx-1, :]
        cn[1, :]  .= 0.0          # Dirichlet en entrée
    end
    return cn
end

# ---------- Boucle en temps ----------
function simulate(U, V, P, D, k, dx, dy, dt, nsteps)
    c  = zeros(size(P))
    cn = similar(c)

    every  = max(1, nsteps ÷ 40)         # ~40 images pour l'animation
    frames = Matrix{Float64}[]
    times  = Float64[]

    for n in 1:nsteps
        step!(cn, c, U, V, P, D, k, dx, dy, dt)
        c, cn = cn, c                    # échange des tableaux (sans copie)
        if n % every == 0 || n == nsteps
            push!(frames, copy(c))
            push!(times, n * dt)
        end
    end
    return frames, times
end

frames, times = simulate(U, V, P, D, k, dx, dy, dt, nsteps)
cmax = maximum(maximum, frames)

# ---------- Visualisation ----------
# Image finale (heatmap attend une matrice de taille (length(y), length(x)) -> transposée)
plt = heatmap(x, y, frames[end]';
              xlabel = "x [m]", ylabel = "y [m]",
              title = "Concentration à t = $(round(times[end]; digits = 1)) s",
              color = :viridis, clims = (0, cmax),
              aspect_ratio = :equal, xlims = (0, Lx), ylims = (0, Ly))
scatter!(plt, [xs], [ys]; color = :red, marker = :x, label = "source")
savefig(plt, "resultat_2d.png")
display(plt)

# Animation
anim = Animation()
for (f, t) in zip(frames, times)
    p = heatmap(x, y, f';
                xlabel = "x [m]", ylabel = "y [m]",
                title = "t = $(round(t; digits = 2)) s",
                color = :viridis, clims = (0, cmax),
                aspect_ratio = :equal, xlims = (0, Lx), ylims = (0, Ly))
    scatter!(p, [xs], [ys]; color = :red, marker = :x, label = "")
    frame(anim, p)
end
gif(anim, "pollution_2d.gif"; fps = 12)