function alpha = arjimo(x,d,f,gradf)
  c=0.5;
  tau=0.5;
  m = dot(gradf(x),d);
  t = -c*m;
  alpha = 1;
  while (f(x) < alpha*t + f(x+alpha*d))
    alpha = tau*alpha;
  end
end
