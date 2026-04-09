float calculateGross(float payrate, float hoursWorked){

    float overtime = 0;
    float gross = 0;

    if(hoursWorked > 40) 
    {
        overtime = hoursWorked - 40;
        overtime = (payrate * 1.5) * overtime;
    }

    gross = (payrate * hoursWorked) + overtime;

    return gross;
}