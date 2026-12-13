function alpha=quadratique_alpha(x,d)
  d_1=d(1);
  d_2=d(2);
  x_1=x(1);
  x_2=x(2);
  numerateur = 2*d_2+12*d_1 -(2*d_1*x_1 +6*x_2*d_1 + 6*d_2*x_1 +50*x_2*d_2);
  denominateur = 2*d_1^2 + 12*d_2*d_1 + 50*d_2^2;
  alpha = numerateur/denominateur;
end
