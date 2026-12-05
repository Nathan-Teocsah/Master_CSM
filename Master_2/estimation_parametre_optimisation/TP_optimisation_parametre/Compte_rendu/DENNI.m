function y = DENNI(x)

    n = length(x);

    y = 0;

    for k = 1:n
        y = y + k*x(k)^2;
    end

    y = y + sum(x)^2;

end

