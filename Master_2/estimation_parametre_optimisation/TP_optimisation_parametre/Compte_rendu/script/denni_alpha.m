function alpha=denni_alpha(x,d)
  n=length(x);
  if abs(d(1))<1e-8 && abs(d(2)) < 1e-8
    alpha = 0;
  else
    Sx=0;
    Sd=0;
    Sxd=0;
    Sdd=0;
    for i=1:n
      Sx = Sx + x(i);
      Sd = Sd + d(i);
      Sxd = Sxd + i*x(i)*d(i);
      Sdd = Sdd + i*d(i)^2;
    end
    numerateur = Sxd + Sx*Sd;
    denominateur = Sdd + Sd^2;
    alpha = -numerateur/denominateur;
  end
end
